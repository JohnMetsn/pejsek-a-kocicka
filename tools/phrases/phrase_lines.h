// Phrase lines (source of truth). Not compiled into the watch app: tools/phrases/gen.sh packs them
// into resources/data/phrases.bin + src/c/phrases_off.h. Edit here, then run tools/phrases/gen.sh.
#define HEART "\001"
#define NOTE "\002"

static const char GEN_L[] =
  "AHOY THERE!" "\0" "HAF HAF!" "\0" "MNAU." "\0" 
  "WE TALKED ABOUT YOU!" "\0" "YOU LOOK GOOD TODAY." "\0" "PSST. HI!" "\0" "WAVE BACK!" "\0" 
  "IS IT SNACK TIME?" "\0"
  "I CHASED MY TAIL. I WON." "\0" 
  "WHO'S A GOOD DOG? ME!" "\0" 
  "I BROKE... NOTHING!" "\0" 
  "HIGH FIVE! HIGH PAW!" "\0"
  "ZOOMIES INCOMING!" "\0" "THAT'S PAWSOME." "\0" "YOU'VE GOT TO BE KITTEN ME." "\0"
  "IMPAWSIBLE!" "\0" 
  "THE CLOCK IS OUR FRIEND." "\0" 
  "WHICH DIGIT IS YOURS?" "\0" "THE COLON WINKED AT ME." "\0" 
  "NICE WRIST YOU HAVE." "\0" 
  "TIME FLIES. WE RUN." "\0" "THE 7 LOOKS LIKE A HAT." "\0" "THE 8 IS A SNOWMAN." "\0"
  "THE 0 IS A DONUT." "\0" "I SAT ON THE 1. OOPS." "\0" 
  "ADVENTURE TIME!" "\0" 
  "COLD NOSE = HAPPY DOG." "\0" "THE MOUSE OWES US MONEY." "\0"
  "I'M NOT LOST, I'M EXPLORING" "\0"
  "DOGGY TRIED TO WHISTLE." "\0" "KITTY IS IN CHARGE TODAY." "\0" 
  "SNIFF SNIFF... YOU!" "\0" "YOU SMELL LIKE ADVENTURE." "\0";

static const char YOU_L[] =
  "HI! WE MISSED YOU." "\0" "YOU'RE DOING GREAT." "\0" "TREAT YOURSELF TODAY." "\0" "STAND UP AND STRETCH!" "\0"
  "SHOULDERS DOWN!" "\0" "BREATHE IN... AND OUT." "\0" "YOU'VE GOT THIS!" "\0" "PROUD OF YOU!" "\0"
  "LOOK OUT THE WINDOW!" "\0" "SAY HI TO A FRIEND!" "\0" "YOU MAKE US WAG." "\0"
  "YOU ARE OUR FAVOURITE" "\0"
  "WE " HEART " YOU." "\0" "BE KIND TO YOURSELF." "\0"
  "TINY STEPS COUNT TOO." "\0" 
  "A WALK FIXES MOST THINGS." "\0" "IT'S @T. PERFECT TIME." "\0";

static const char CAPEK_L[] =
  "AHOJ!" "\0" "NAZDAR!" "\0" "HAF! MEANS HELLO." "\0" "MNAU IS CZECH FOR MEOW." "\0" "DOBRY DEN!" "\0"
  "WE'RE FROM PRAGUE-ISH." "\0" "WE BAKED A CAKE." "\0" "IT HAD SAUSAGE IN IT." "\0"
  "WE MOPPED WITH OUR FUR." "\0" "TORN TROUSERS. AGAIN." "\0"
  "OUR LETTER IS ALL BLOTS." "\0" "WIPE YOUR PAWS!" "\0" "JOSEF CAPEK DREW US." "\0"
  "SINCE 1929 AND STILL CUTE." "\0" "A KNEDLIK, PLEASE!" "\0" 
  "POHADKA TIME!" "\0" 
  "WE KEEP HOUSE LIKE GROWN-UPS" "\0" ;

static const char TOYS_L[] =
  "WANT TO SEE OUR TOYS?" "\0" "THE SHELF IS FILLING UP!" "\0" "WEAR US MORE, GET TOYS!" "\0"
  "NEW TOYS COME WITH TIME." "\0" "WE SHARE. MOSTLY." "\0" "THE BALL IS MINE. OURS." "\0"
  "MORE HOURS, MORE FUN." "\0" "GUESS THE NEXT TOY!" "\0" ;

static const char MORN_L[] =
  "GOOD MORNING!" "\0" "RISE AND SHINE!" "\0" "MORNING, SUNSHINE!" "\0" "COFFEE FIRST." "\0"
  "IS IT BREAKFAST YET?" "\0" "I DREAMT OF SAUSAGES." "\0" "FIVE MORE MINUTES..." "\0" 
  "BED HAIR, DON'T CARE." "\0" "TOAST? TOAST!" "\0" "@T. YAWN. HI!" "\0"
  "MORNING STRETCH!" "\0";

static const char AFTN_L[] =
  "LUNCH WAS DELICIOUS." "\0" "AFTERNOON NAP?" "\0" "@T. TEA TIME?" "\0" "HALFWAY THERE!" "\0"
  "SIESTA O'CLOCK." "\0" "THE SUN IS LAZY TOO." "\0" "STILL GOING STRONG!" "\0" "A SNACK TO KEEP GOING?" "\0"
  "IT'S @T. WIGGLE TIME!" "\0";

static const char EVE_L[] =
  "GOOD EVENING!" "\0" "@T. SNACK O'CLOCK!" "\0" "DINNER SMELLS GOOD." "\0" "SLIPPERS ON!" "\0"
  "LONG DAY? SIT DOWN." "\0" "STORY TIME SOON?" "\0" "WE SAVED YOU A SEAT." "\0"
  "THE STARS ARE COMING." "\0" "PYJAMAS AT @T?" "\0";

static const char NIGHT_L[] =
  "SHH... SWEET DREAMS." "\0" "STILL UP?" "\0" "IT'S @T. BED!" "\0" "GOOD NIGHT!" "\0" "ZZZ... HUH? HI." "\0"
  "COUNT SHEEP. OR BONES." "\0" "THE MOON SAYS HI." "\0" "WE'RE ASLEEP. MOSTLY." "\0" "NIGHT NIGHT!" "\0"
  "SHH, THE CLOCK NAPS." "\0" "A NOISE? IT WAS ME." "\0" "DREAMING OF BONES." "\0" "THE STARS ARE OUT!" "\0"
  "OWLS ARE AWAKE. NOT US." "\0" "TUCK YOUR TOES IN." "\0" "PILLOW FIGHT? TOMORROW." "\0"
  "SHH... THE MOUSE SLEEPS." "\0" 
  "I DON'T SNORE. HE DOES." "\0" "SLEEP TIGHT!" "\0" "DON'T LET THE FLEAS BITE." "\0"
  "SEE YOU IN THE MORNING." "\0";

static const char MON_L[] =
  "MONDAY? ALREADY?" "\0" "MONDAYS NEED SNACKS." "\0" "BRAVE THE MONDAY!" "\0"
  "MONDAY BLUES? WE'RE ORANGE." "\0" "NEW WEEK, NEW TRICKS." "\0" "COFFEE. MONDAY. GO." "\0";

static const char FRI_L[] =
  "FRIDAY!!!" "\0" "IT'S FRIDAY. WAG!" "\0" "WEEKEND IS NEAR!" "\0" "FRIDAY DANCE!" "\0"
  "ALMOST WEEKEND!" "\0" "TGIF! WAG IF!" "\0";

static const char WKND_L[] =
  "HAPPY @D!" "\0" "NO ALARMS TODAY!" "\0" "WEEKEND ADVENTURE?" "\0" "SLEEP IN, YOU EARNED IT." "\0"
  "PANCAKES? WEEKEND RULES." "\0" "LAZY @D!" "\0" "PICNIC WEATHER?" "\0";

static const char MIDW_L[] =
  "HAPPY @D!" "\0" "@D. HANG IN THERE." "\0" "HUMP DAY... CAMEL?" "\0" "@D IS A FINE DAY." "\0"
  "IS IT FRIDAY YET? NO." "\0";

static const char RAIN_L[] =
  "SPLISH SPLASH!" "\0" "PUDDLES! BEST DAY!" "\0" "NICE WEATHER FOR DUCKS." "\0" "UMBRELLA? CHECK." "\0"
  "MY FUR IS SOGGY." "\0" "RAINING CATS AND DOGS. HI!" "\0" "WET DOG SMELL INCOMING." "\0" "BOOTS ON!" "\0"
  "DON'T FORGET YOUR HOOD!" "\0";

static const char STORM_L[] =
  "BOOM? NOT SCARED!" "\0" "STAY INSIDE!" "\0" "THUNDER = BIG BARK." "\0" "UNDER THE BLANKET!" "\0"
  "FLASH! SAY CHEESE." "\0";

static const char SNOW_L[] =
  "SNOW! SNOW! SNOW!" "\0" "SNOWBALL FIGHT?" "\0" "MY PAWS ARE COLD." "\0" "LET'S BUILD A SNOWMAN!" "\0"
  "SLED TIME!" "\0" "CATCH A SNOWFLAKE!" "\0" "SNOWY @D!" "\0"
  "HOT COCOA PLEASE." "\0";

static const char HOT_L[] =
  "HOT HOT HOT!" "\0" "@C? I'M MELTING." "\0" "ICE CREAM, PLEASE!" "\0" "SHADE IS MY FRIEND." "\0"
  "SUNSCREEN ON YOUR NOSE!" "\0" "TOO HOT FOR FUR." "\0" "DRINK WATER! @C!" "\0";

static const char COLD_L[] =
  "BRRR! @C!" "\0" "SCARF ON!" "\0" "COLD NOSE, WARM HEART." "\0" "MITTENS FOR MY PAWS?" "\0"
  "IT'S @C. HUG?" "\0" "HOT SOUP TIME." "\0" "MY WHISKERS FROZE." "\0";

static const char MILD_L[] =
  "IT'S @C. JUST RIGHT." "\0" "@C. NOT TOO BAD." "\0" "@C. JACKET OPTIONAL." "\0" "@C. COMFY." "\0";

static const char SUN_L[] =
  "SUNNY DAY!" "\0" "SUNGLASSES ON." "\0" "THE SUN SAYS HI!" "\0" "LET'S GO OUTSIDE!" "\0" "BLUE SKY!" "\0";

static const char FOG_L[] =
  "WHERE DID EVERYTHING GO?" "\0" "FOGGY! HELLO?" "\0" "I CAN'T SEE MY TAIL." "\0" "SPOOKY FOG." "\0";

static const char WIND_L[] =
  "HOLD ON TO YOUR HAT!" "\0" "KITE WEATHER!" "\0" "MY EARS ARE FLYING." "\0" "WHOOSH!" "\0"
  "WINDY! HOLD MY PAW." "\0";

static const char SPRING_L[] =
  "FLOWERS EVERYWHERE!" "\0" "SPRING! ACHOO!" "\0" "BIRDS ARE BACK!" "\0" "BUTTERFLY ALERT!" "\0"
  "EVERYTHING IS GREEN!" "\0";

static const char SUMMER_L[] =
  "SUMMER HOLIDAYS!" "\0" "BEACH DAY?" "\0" "LONG DAYS, SHORT NAPS." "\0" "WATERMELON TIME!" "\0"
  "BARE PAWS SEASON." "\0";

static const char AUTUMN_L[] =
  "LEAF PILE! JUMP!" "\0" "MUSHROOM SEASON!" "\0" "CRUNCHY LEAVES!" "\0" "COSY SWEATER TIME." "\0"
  "CHESTNUTS!" "\0";

static const char WINTER_L[] =
  "WINTER IS COSY." "\0" "SHORT DAYS, LONG NAPS." "\0" "WARM SOCKS ON?" "\0" "COCOA SEASON!" "\0"
  "HOT COCOA, PLEASE." "\0";

static const char STEPHI_L[] =
  "@S OF USUAL! WOW!" "\0" "LOOK AT YOU GO!" "\0" "STEP CHAMPION!" "\0" "YOUR LEGS ROCK!" "\0"
  "WE CAN'T KEEP UP!" "\0" "@S! HIGH PAW!" "\0" "YOU WALKED A LOT TODAY." "\0";

static const char STEPLO_L[] =
  "WALK? WALK! WALK!" "\0" "A LITTLE STROLL?" "\0" "LEGS NEED A STRETCH." "\0" "@S OF USUAL. GO GO!" "\0"
  "ONE LAP AROUND THE ROOM?" "\0" "LET'S MOVE THOSE PAWS!" "\0"
  "WE'LL WALK WITH YOU." "\0";

static const char SLEEPBAD_L[] =
  "SHORT NIGHT? COFFEE." "\0" "NAP LATER, PROMISE." "\0" "YAWN... ME TOO." "\0" "BE GENTLE TODAY." "\0"
  "EARLY BED TONIGHT?" "\0" "SLEEPY HEAD!" "\0";

static const char SLEEPOK_L[] =
  "SLEPT LIKE A LOG!" "\0" "WELL RESTED!" "\0" "FRESH AS A DAISY." "\0" "GREAT NIGHT, RIGHT?" "\0";

static const char BATT_L[] =
  "BATTERY LOW. FEED US!" "\0" "CHARGER, PLEASE?" "\0" "WE'RE HUNGRY FOR VOLTS." "\0"
  "BONE? NO. CHARGER!" "\0" "SLEEPY BATTERY." "\0" "PLUG ME IN, PLEASE." "\0";

static const char PHONE_L[] =
  "WHERE'S YOUR PHONE?" "\0" "PHONE? HELLO?" "\0" "NO PHONE, NO WEATHER." "\0" "WE'LL WRITE A LETTER." "\0"
  "DID THE PHONE RUN AWAY?" "\0" "PHONE IS OUT OF REACH." "\0";

static const char MUSIC_L[] =
  NOTE " LA LA LA " NOTE "\0" "I LOVE THIS SONG!" "\0" "DANCE WITH US!" "\0" "TURN IT UP!" "\0"
  NOTE " WOOF WOOF " NOTE "\0" "WE GOT THE BEAT!" "\0" NOTE " MNAU MNAU " NOTE "\0";

static const char BEACH_L[] =
  "SAND IN MY FUR." "\0" "SEASHELLS!" "\0" "SURF'S UP!" "\0" "DON'T EAT THE SAND." "\0"
  "THE SEA IS SALTY!" "\0" "I SAW A CRAB!" "\0";

static const char FOREST_L[] =
  "SMELL THE PINES!" "\0" "A SQUIRREL! WHERE?" "\0" "MUSHROOM HUNTING!" "\0" "SHH, A DEER!" "\0"
  "FOREST BATHING." "\0";

static const char HOME_L[] =
  "HOME SWEET HOME." "\0" "KETTLE'S ON!" "\0" "COSY IN HERE." "\0" "SHOES OFF, PLEASE!" "\0"
  "THE STOVE IS WARM." "\0";

static const char ROBOT_L[] =
  "BEEP BOOP!" "\0" "THE ROBOT IS OUR FRIEND." "\0" "R.U.R. SAYS HI!" "\0" "JOSEF CAPEK NAMED ROBOTS!" "\0"
  "ROBOTA MEANS HARD WORK." "\0" "DOES IT RUN ON BONES?" "\0" "01001000 01001001!" "\0";

static const char XMAS_L[] =
  "MERRY CHRISTMAS!" "\0" "VESELE VANOCE!" "\0" "PRESENTS!" "\0" "COOKIES FOR ALL!" "\0"
  "IS THAT A CARP?" "\0" "JINGLE BARKS!" "\0";

static const char MIKULAS_L[] =
  "MIKULAS IS COMING!" "\0" "WE WERE GOOD. MOSTLY." "\0" "A DEVIL! RUN!" "\0" "CANDY OR COAL?" "\0";

static const char NYE_L[] =
  "HAPPY NEW YEAR!" "\0" "PF @Y!" "\0" "FIREWORKS!" "\0" "BOOM! WOW!" "\0" "NEW YEAR, NEW TRICKS!" "\0";

static const char EASTER_L[] =
  "HAPPY EASTER!" "\0" "EGG HUNT!" "\0" "PAINTED EGGS!" "\0" "THE BUNNY WAS HERE!" "\0"
  "VESELE VELIKONOCE!" "\0";

static const char OCT28_L[] =
  "HAPPY BDAY, CZECHIA!" "\0" "28 OCTOBER 1918!" "\0" "VIVAT CZECHIA!" "\0" "FLAGS OUT!" "\0";

static const char HALLOW_L[] =
  "BOO!" "\0" "TRICK OR TREAT!" "\0" "SPOOKY!" "\0" "I'M A GHOST. WOOO." "\0" "PUMPKIN TIME!" "\0";

static const char VALEN_L[] =
  "BE MY VALENTINE!" "\0" "I " HEART " YOU!" "\0" "LOVE IS IN THE AIR." "\0" HEART " " HEART " " HEART "\0"
  "HUGS FOR YOU!" "\0";

static const char JULY4_L[] =
  "HAPPY 4TH!" "\0" "FIREWORKS TONIGHT!" "\0" "STARS AND STRIPES!" "\0" "BBQ! BBQ!" "\0";

static const char CANADA_L[] =
  "HAPPY CANADA DAY!" "\0" "MAPLE SYRUP!" "\0" "EH?" "\0" "OH, CANADA!" "\0";

static const char THANKS_L[] =
  "HAPPY THANKSGIVING!" "\0" "THANK YOU FOR YOU!" "\0" "PIE! PIE! PIE!" "\0" "SO THANKFUL!" "\0";

static const char RUR_L[] =
  "R.U.R. DAY!" "\0" "ROBOTS WERE BORN TODAY." "\0" "1921: ROBOTS!" "\0" "THANKS, KAREL!" "\0"
  "ROBOTS, UNITE!" "\0";

static const char PARTY_L[] =
  "100 DAYS TOGETHER!" "\0" "PARTY TIME!" "\0" "CAKE FOR EVERYONE!" "\0" "THANK YOU FOR WEARING US!" "\0";

static const char ANNIV_L[] =
  "ONE YEAR TOGETHER!" "\0" "HAPPY ANNIVERSARY!" "\0" "365 DAYS OF WAGS!" "\0" "BEST YEAR EVER!" "\0";


// ---- 1.1: Swedish words for everyone, and the new holidays (each names its day)
static const char SWEDE_L[] =
  "HEJ HEJ!" "\0" "FIKA TIME?" "\0" "LAGOM." "\0" "TACK!" "\0" "HEJ FROM US!" "\0" "MYSIGT." "\0"
  "TACK S\003 MYCKET!" "\0" "HELLO, SWEDEN!" "\0";
static const char VALB_L[] =
  "HAPPY VALBORG!" "\0" "SPRING IS HERE!" "\0" "BONFIRE NIGHT!" "\0" "BYE BYE, WINTER!" "\0" "WARM PAWS BY THE FIRE." "\0";
static const char SEDAY_L[] =
  "HAPPY NATIONAL DAY, SWEDEN!" "\0" "HURRA, SVERIGE!" "\0" "BLUE AND YELLOW!" "\0" "6 JUNE. HURRA!" "\0";
static const char MIDS_L[] =
  "GLAD MIDSOMMAR!" "\0" "SM\003 GRODORNA!" "\0" "FLOWER CROWNS ON!" "\0" "DANCE LIKE A FROG!" "\0"
  "STRAWBERRIES!" "\0" "THE LONGEST DAY!" "\0";
static const char KRAFT_L[] =
  "SK\003L!" "\0" "KR\004FTSKIVA TIME!" "\0" "PAPER HATS ON!" "\0" "CRAYFISH PARTY!" "\0" "SING, THEN SK\003L!" "\0";
static const char KANEL_L[] =
  "CINNAMON BUN DAY!" "\0" "KANELBULLENS DAG!" "\0" "FIKA WITH BUNS!" "\0" "SMELLS LIKE CINNAMON." "\0";
static const char LUCIA_L[] =
  "GLAD LUCIA!" "\0" "SANTA LUCIA..." "\0" "CANDLES IN THE DARK." "\0" "SAFFRON BUNS!" "\0" "LUCIA IS HERE!" "\0";
static const char SEMLA_L[] =
  "SEMLA DAY!" "\0" "CREAM ON MY NOSE." "\0" "ONE MORE SEMLA?" "\0" "SEMMELDAGEN!" "\0";
static const char PATR_L[] =
  "HAPPY ST PATRICK'S!" "\0" "GO GREEN!" "\0" "LUCKY SHAMROCK!" "\0" "A LITTLE JIG!" "\0";
static const char LUNAR_L[] =
  "HAPPY LUNAR NEW YEAR!" "\0" "RED LANTERNS!" "\0" "DRAGON DANCE!" "\0" "GOOD LUCK ALL YEAR!" "\0";

#define PHRASE_GROUPS(X) X(GEN) X(YOU) X(CAPEK) X(TOYS) X(MORN) X(AFTN) X(EVE) X(NIGHT) X(MON) X(FRI) X(WKND) X(MIDW) X(RAIN) X(STORM) X(SNOW) X(HOT) X(COLD) X(MILD) X(SUN) X(FOG) X(WIND) X(SPRING) X(SUMMER) X(AUTUMN) X(WINTER) X(STEPHI) X(STEPLO) X(SLEEPBAD) X(SLEEPOK) X(BATT) X(PHONE) X(MUSIC) X(BEACH) X(FOREST) X(HOME) X(ROBOT) X(XMAS) X(MIKULAS) X(NYE) X(EASTER) X(OCT28) X(HALLOW) X(VALEN) X(JULY4) X(CANADA) X(THANKS) X(RUR) X(PARTY) X(ANNIV) X(SWEDE) X(VALB) X(SEDAY) X(MIDS) X(KRAFT) X(KANEL) X(LUCIA) X(SEMLA) X(PATR) X(LUNAR)
