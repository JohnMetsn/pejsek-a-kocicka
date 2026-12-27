// The watch's side of look.h: the motion stream at the right pace, and the light. MIT, John Metsn.
#pragma once
#include <pebble.h>
#include "look.h"

static bool s_look_every;  // single samples are being delivered now
static void look_subscribe(AccelDataHandler handler) {
  s_look_every = false;
  accel_data_service_subscribe(LOOK_BATCH, handler);
  accel_service_set_sampling_rate(ACCEL_SAMPLING_10HZ);
}
// Call at the end of the accelerometer handler, unless it has just subscribed to something else.
static void look_pace(void) {
  if (look_near == s_look_every) return;
  s_look_every = look_near;
  accel_service_set_samples_per_update(look_near ? 1 : LOOK_BATCH);
}
// The system lights up only on a sharp movement, so a calm look in the dark would show nothing. Asking for the usual short
// light keeps the wearer's own settings: the ambient sensor, the timeout and a backlight that is switched off. What the
// system does not check here is Quiet Time and sleep.
static void look_light(void) {
  if (quiet_time_is_active()) return;
#if defined(PBL_HEALTH)
  if (health_service_peek_current_activities() & (HealthActivitySleep | HealthActivityRestfulSleep)) return;
#endif
  light_enable_interaction();
#if defined(LOOK_DEBUG)
  APP_LOG(APP_LOG_LEVEL_INFO, "LOOK, light %d", light_is_on());
#endif
}
