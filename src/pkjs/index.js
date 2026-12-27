// Doggy & Kitty PKJS: weather (Pebble weather plugin), music playing (Android music plugin),
// settings page messages and the wear-time report for the settings page.
var COND = ['sun', 'partly_cloudy', 'cloudy', 'light_rain', 'heavy_rain', 'light_snow', 'heavy_snow', 'rain_and_snow', 'unknown'];
var DEFAULTS = { trigger: 3, anim: 6, bubbles: 1, hol: 15, units: 0, clock: 0, quiet: 1, lamp: 1, location: '' };
var STORE = 'doggykitty.settings';
var wornHours = 0;
var lastMusic = -1, latest = null, pending = null, weatherSub = null, musicSub = null, prefSub = null;
var places = {}, arrival = [], order = [], prefNames = {};

function log(m) { console.log('[DoggyKitty] ' + m); }
function settings() {
  var s = {}, k;
  for (k in DEFAULTS) s[k] = DEFAULTS[k];
  try { var saved = JSON.parse(localStorage.getItem(STORE) || '{}'); for (k in saved) if (k in DEFAULTS) s[k] = saved[k]; if (saved.hol !== undefined && !saved.v) s.hol |= 8; } catch (e) {}  // before 1.2 the Swedish days were always on
  return s;
}
function saveSettings(s) { s.v = 2; localStorage.setItem(STORE, JSON.stringify(s)); }
function settingsMessage(s) {
  return { S_TRIGGER: s.trigger, S_ANIM: s.anim, S_BUBBLES: s.bubbles, S_HOL: s.hol, S_UNITS: s.units, S_CLOCK: s.clock, S_QUIET: s.quiet, S_LAMP: s.lamp };
}
// one AppMessage in flight at a time; a newer message with the same label replaces a queued one
var queue = [], busy = false;
function pump() {
  if (busy || !queue.length) return;
  var item = queue.shift(), tries = item.tries || 0;
  busy = true;
  Pebble.sendAppMessage(item.msg, function () { busy = false; pump(); }, function (e) {
    busy = false;
    if (tries < 2) { item.tries = tries + 1; queue.unshift(item); setTimeout(pump, 1000); }
    else { log('send ' + item.label + ' failed'); pump(); }
  });
}
function send(msg, label) {
  for (var i = 0; i < queue.length; i++) if (queue[i].label === label) { queue[i] = { msg: msg, label: label }; return; }
  queue.push({ msg: msg, label: label });
  pump();
}

// ---------------------------------------------------------------- weather
function num(p) { return p && p.numericValue ? p.numericValue : null; }
function toC(v, u) { return u === '°F' ? (v - 32) * 5 / 9 : v; }
function toMs(v, u) { if (u === 'km/h') return v / 3.6; if (u === 'mph') return v * 0.44704; if (u === 'knots') return v * 0.514444; return v; }
function nameOf(inst) { var n = inst.properties && inst.properties.name; return n && n.shortText ? n.shortText.text : ''; }
function chosenId() {
  var s = settings();
  if (s.location && places[s.location]) return s.location;
  for (var i = 0; i < order.length; i++) if (places[order[i]]) return order[i];
  return arrival[0];
}
function listLocations() {
  var ids = order.slice();
  arrival.forEach(function (id) { if (ids.indexOf(id) < 0) ids.push(id); });
  return ids.map(function (id) { return { id: id, name: prefNames[id] || (places[id] && places[id].name) || id }; });
}
function publish() {
  var id = chosenId();
  if (!id) return;
  var p = places[id].properties, msg = {};
  var t = num(p.temperature);
  msg.TEMP_C10 = t ? Math.round(toC(t.value, t.unit) * 10) : 180;
  msg.UNIT_F = t && t.unit === '°F' ? 1 : 0;
  var cc = p.condition_code || {};
  var code = (cc.shortText && cc.shortText.text) || (cc.longText && cc.longText.text) || 'unknown';
  msg.COND = Math.max(0, COND.indexOf(code));
  var ws = num(p.wind_speed); msg.WIND10 = ws ? Math.round(toMs(ws.value, ws.unit) * 10) : 20;
  var hu = num(p.humidity); msg.HUMIDITY = hu ? Math.round(hu.value) : 40;
  if (p.sunrise && p.sunrise.timestamp) msg.SUNRISE = p.sunrise.timestamp.value;
  if (p.sunset && p.sunset.timestamp) msg.SUNSET = p.sunset.timestamp.value;
  latest = msg;
  if (pending) return;
  pending = setTimeout(function () { pending = null; log('weather: ' + code + ' ' + msg.TEMP_C10 / 10 + ' C'); send(latest, 'weather'); }, 250);
}
function onWeather(env) {
  env.instances.forEach(function (inst) {
    var id = inst.instanceId, cur = places[id] || (places[id] = { name: '', properties: {} });
    if (arrival.indexOf(id) < 0) arrival.push(id);
    for (var k in inst.properties) cur.properties[k] = inst.properties[k];
    cur.name = nameOf(inst) || cur.name;
  });
  publish();
}
function subscribeAll() {
  if (typeof Pebble.subscribeToSource !== 'function') { log('plugins not available (Pebble app 1.18+ with the plugins preview needed)'); return; }
  try {
    if (weatherSub) weatherSub.unsubscribe();
    weatherSub = Pebble.subscribeToSource({ category: 'weather', item: 'location',
      properties: ['name', 'temperature', 'condition_code', 'wind_speed', 'humidity', 'sunrise', 'sunset'],
      onData: onWeather, onError: function (e) { log('weather: ' + e.code); } });
    if (!prefSub) prefSub = Pebble.subscribeToSource({ category: 'preferences', item: 'weather_location', properties: ['name'],
      onData: function (env) { order = env.instances.map(function (i) { return i.instanceId; }); env.instances.forEach(function (i) { prefNames[i.instanceId] = nameOf(i); }); publish(); },
      onError: function (e) { log('weather_location: ' + e.code); } });
    if (!musicSub) musicSub = Pebble.subscribeToSource({ category: 'music', item: 'track', properties: ['playing'],
      onData: function (env) {
        var inst = env.instances && env.instances[0], pl = inst && inst.properties && inst.properties.playing;
        var on = pl && (pl.boolean !== undefined ? pl.boolean : pl.booleanValue);
        on = on ? 1 : 0;
        if (on !== lastMusic) { lastMusic = on; send({ MUSIC: on }, 'music'); }
      },
      onError: function (e) { log('music: ' + e.code + ' (Android only, needs the music permission)'); } });
  } catch (e) { log('subscribe failed: ' + e); }
}

// ---------------------------------------------------------------- settings page
Pebble.addEventListener('configmessage', function (e) {
  var m = e.data || {};
  if (m.type === 'get') e.respond({ settings: settings(), locations: listLocations(), wornHours: wornHours });
  else if (m.type === 'set') {
    var s = settings(), before = s.location;
    for (var k in m.settings) if (k in DEFAULTS) s[k] = m.settings[k];
    saveSettings(s);
    send(settingsMessage(s), 'settings');
    if (s.location !== before) publish();
    e.respond({ ok: true });
  } else if (m.type === 'preview') { send({ DEMO: 1 }, 'preview'); e.respond({ ok: true }); }
  else if (m.type === 'reset') { send({ S_RESET: 1 }, 'reset'); wornHours = 0; e.respond({ ok: true }); }
  else e.respond({ error: 'unknown' });
});

// ---------------------------------------------------------------- lifecycle
Pebble.addEventListener('ready', function () { log('ready'); send(settingsMessage(settings()), 'settings'); subscribeAll(); });
Pebble.addEventListener('appmessage', function (e) {
  var p = e.payload || {};
  if (p.WORN_H !== undefined) wornHours = p.WORN_H;
  if (p.HELLO !== undefined) {
    send(settingsMessage(settings()), 'settings');
    if (latest) send(latest, 'weather');
    if (lastMusic === 1) send({ MUSIC: 1 }, 'music');
  }
});
