// Minimal host stand-in for <pebble.h> so the scene/act/plan/hud code renders on the Mac.
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
typedef struct GContext GContext;
typedef union { uint8_t argb; } GColor;
#define GColorBlackARGB8 ((uint8_t)0xC0)
#define GColorWhiteARGB8 ((uint8_t)0xFF)
#define TRIG_MAX_ANGLE 0x10000
#define TRIG_MAX_RATIO 0xffff
static inline int32_t sin_lookup(int32_t a){ return (int32_t)lround(sin(a*6.283185307179586/65536.0)*65535.0); }
static inline int32_t cos_lookup(int32_t a){ return (int32_t)lround(cos(a*6.283185307179586/65536.0)*65535.0); }
#define APP_LOG(level, ...) do{ fprintf(stderr, __VA_ARGS__); fputc('\n', stderr);}while(0)
#define APP_LOG_LEVEL_INFO 0
#define APP_LOG_LEVEL_DEBUG 0
#define APP_LOG_LEVEL_WARNING 0
extern int g_host_round;
#define PBL_IF_ROUND_ELSE(a, b) (g_host_round ? (a) : (b))
#define HOST_STUB 1
