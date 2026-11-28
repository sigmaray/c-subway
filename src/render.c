#include "render.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Subway Surfers–inspired: bright noon sky, neon city, Jake-like runner. */
#define SKY_TOP 0xFF1E88E5u
#define SKY_MID 0xFF4FC3F7u
#define SKY_HORIZON 0xFFFFE0B2u
#define FOG_COLOR 0xFF90CAF9u
#define COL_SUN 0xFFFFF59Du
#define COL_SUN_GLOW 0xFFFFECB3u
#define COL_CLOUD 0xFFFFFFFAu
#define COL_PLAYER 0xFFF5F5F5u
#define COL_PLAYER_VEST 0xFF64B5F6u
#define COL_PLAYER_SHIRT 0xFFE53935u
#define COL_PLAYER_SKIN 0xFFFFCC80u
#define COL_PLAYER_SHOE 0xFF43A047u
#define COL_PLAYER_SHOE_ACCENT 0xFFE53935u
#define COL_PLAYER_HAIR 0xFF5D4037u
#define COL_PLAYER_PACK 0xFFE53935u
#define COL_PLAYER_PANTS 0xFF42A5F5u
#define COL_PLAYER_CAP 0xFFE53935u
#define COL_PLAYER_CAP_FRONT 0xFFFFFFFFu
#define COL_BOARD 0xFF00E5FFu
#define COL_BOARD_GLOW 0xFF76FFFFu
#define COL_BARRIER 0xFFFFD600u
#define COL_BARRIER_ACCENT 0xFF212121u
#define COL_HURDLE_POST 0xFF78909Cu
#define COL_HURDLE_POST_CAP 0xFFFFEA00u
#define COL_HURDLE_RAIL 0xFFFFD600u
#define COL_HURDLE_RAIL_STRIPE 0xFF212121u
#define COL_HURDLE_BASE 0xFF455A64u
#define COL_HURDLE_ARROW 0xFF00E5FFu
#define COL_HURDLE_GLOW 0xFFFFF59Du
#define COL_OVERHEAD 0xFFFFD600u
#define COL_OVERHEAD_STRIPE 0xFF212121u
#define COL_OVERHEAD_POST 0xFF546E7Au
#define COL_OVERHEAD_LIGHT 0xFFFFF8E1u
#define COL_OVERHEAD_BRACE 0xFF78909Cu
#define COL_CRATE 0xFF8D6E63u
#define COL_CRATE_PLANK 0xFF6D4C41u
#define COL_CRATE_STRIPE 0xFF5D4037u
#define COL_BARRIER_METAL 0xFF546E7Au
#define COL_BARRIER_LIGHT 0xFFFF5252u
#define COL_TRAIN 0xFF00BCD4u
#define COL_TRAIN_ACCENT 0xFFFF6D00u
#define COL_TRAIN_WINDOW 0xFFE1F5FEu
#define COL_TRAIN_WHEEL 0xFF212121u
#define COL_TRAIN_METAL 0xFF78909Cu
#define COL_TRAIN_LIGHT 0xFFFFFDE7u
#define COL_COIN 0xFFFFD600u
#define COL_COIN_RIM 0xFFFF8F00u
#define COL_COIN_CORE 0xFFFFF59Du
#define COL_MAGNET 0xFF40C4FFu
#define COL_MULTIPLIER 0xFFFFD600u
#define COL_INVINCIBLE 0xFFE040FBu
#define COL_BOOST 0xFF1DE9B6u
#define COL_LAMP 0xFF546E7Au
#define COL_LAMP_GLOW 0xFFFFF8E1u
#define COL_SIGN 0xFF00E5FFu
#define COL_SIGN_ALT 0xFFFF4081u
#define COL_PILLAR 0xFFB0BEC5u
#define COL_TRACK 0xFF4E342Eu
#define COL_TRACK_CENTER 0xFF3E2723u
#define COL_BALLAST 0xFF5D4037u
#define COL_RAIL 0xFF607D8Bu
#define COL_SLEEPER 0xFF3E2723u
#define COL_PLATFORM 0xFF90A4AEu
#define COL_PLATFORM_TOP 0xFFCFD8DCu
#define COL_PLATFORM_EDGE 0xFFFFD600u
#define COL_WALL 0xFF78909Cu
#define COL_WALL_TRIM 0xFFFF6D00u
#define COL_WALL_CAP 0xFFECEFF1u
#define COL_BILLBOARD 0xFFFF4081u
#define COL_BILLBOARD_ALT 0xFF69F0AEu
#define COL_BILLBOARD_FRAME 0xFF263238u
#define COL_AWNING 0xFFFF1744u
#define COL_BUILDING_ACCENT 0xFFFFEA00u
#define COL_BUILDING_ACCENT_COOL 0xFF80D8FFu
#define COL_BUILDING_ACCENT_WARM 0xFFFF80ABu
#define COL_HUD 0xFFFFFFFFu
#define COL_HUD_DIM 0xFFE0E7EFu
#define COL_HUD_OUTLINE 0xFF0D1B2Au
#define COL_HUD_PANEL 0xB31A237Eu
#define COL_HUD_PANEL_SOFT 0x991A237Eu
#define COL_HUD_GOLD 0xFFFFD600u
#define COL_HUD_ACCENT 0xFFFF4081u

static const uint32_t BUILDING_PALETTE[] = {
    0xFFFFAB91u, 0xFFFF80ABu, 0xFF80CBC4u, 0xFFB39DDBu, 0xFFFFE082u,
    0xFF4DD0E1u, 0xFFFF8A80u, 0xFF81D4FAu, 0xFFFFF3E0u};

/* Subway Surfers metro palette — bold primaries with light stripe accents. */
static const uint32_t TRAIN_BODY[] = {
    0xFFFF1744u, 0xFF00C853u, 0xFFFF6D00u, 0xFF2979FFu,
    0xFFAA00FFu, 0xFFD50000u, 0xFF00B0FFu};
static const uint32_t TRAIN_ACCENT[] = {
    0xFFFFF59Du, 0xFF1A237Eu, 0xFF40C4FFu, 0xFFFF4081u,
    0xFFFFD600u, 0xFFFFFFFFu, 0xFFFFAB40u};
static const uint32_t TRAIN_ROOF[] = {
    0xFF37474Fu, 0xFF37474Fu, 0xFF455A64u, 0xFF37474Fu,
    0xFF455A64u, 0xFF37474Fu, 0xFF455A64u};

typedef struct CameraTransform {
  Vec3 position;
  Vec3 target;
  float fov;
} CameraTransform;

typedef struct ProjVert {
  float x, y, z; /* screen x,y and view-space depth */
  int valid;
} ProjVert;

static CameraTransform g_cam;
static int g_cam_ready;
static float *g_zbuf;
static int g_zbuf_w;
static int g_zbuf_h;
static int g_show_cheats;
static uint32_t g_sky_top;
static uint32_t g_sky_mid;
static uint32_t g_sky_horizon;
static uint32_t g_fog_color;
static Vec3 g_light_dir;
static float g_ambient_base;
static float g_diffuse_scale;
static float g_fog_strength;
static float g_fog_start;
static float g_fog_ramp;
static int g_show_sun;
static int g_show_moon;
static int g_split_shading;
static float g_play_ambient_base;
static float g_play_diffuse_scale;
static float g_play_fog_strength;
static uint32_t g_play_fog_color;
static Vec3 g_play_light_dir;
static float g_scene_desaturate;

typedef enum {
  SHADE_SCENE = 0,
  SHADE_GAMEPLAY = 1
} ShadeLayer;

/* Tiny 5x7 font: bits MSB left, 5 columns packed in low 5 bits of each row. */
static const unsigned char FONT_5X7[][7] = {
  /* 0-9 */
  {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}, /* 0 */
  {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}, /* 1 */
  {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F}, /* 2 */
  {0x0E, 0x11, 0x01, 0x06, 0x01, 0x11, 0x0E}, /* 3 */
  {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}, /* 4 */
  {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}, /* 5 */
  {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}, /* 6 */
  {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}, /* 7 */
  {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, /* 8 */
  {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}, /* 9 */
  /* A-Z */
  {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, /* A */
  {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}, /* B */
  {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}, /* C */
  {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}, /* D */
  {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}, /* E */
  {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}, /* F */
  {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}, /* G */
  {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, /* H */
  {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}, /* I */
  {0x01, 0x01, 0x01, 0x01, 0x11, 0x11, 0x0E}, /* J */
  {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}, /* K */
  {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}, /* L */
  {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}, /* M */
  {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}, /* N */
  {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, /* O */
  {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}, /* P */
  {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D}, /* Q */
  {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}, /* R */
  {0x0E, 0x11, 0x10, 0x0E, 0x01, 0x11, 0x0E}, /* S */
  {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}, /* T */
  {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}, /* U */
  {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}, /* V */
  {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11}, /* W */
  {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}, /* X */
  {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}, /* Y */
  {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}, /* Z */
  /* space . : / - + ( ) ! ? = */
  {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, /* space */
  {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C}, /* . */
  {0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00}, /* : */
  {0x01, 0x02, 0x04, 0x08, 0x10, 0x00, 0x00}, /* / */
  {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}, /* - */
  {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00}, /* + */
  {0x04, 0x08, 0x08, 0x08, 0x08, 0x08, 0x04}, /* ( */
  {0x08, 0x04, 0x04, 0x04, 0x04, 0x04, 0x08}, /* ) */
  {0x04, 0x04, 0x04, 0x04, 0x00, 0x00, 0x04}, /* ! */
  {0x0E, 0x11, 0x01, 0x06, 0x04, 0x00, 0x04}, /* ? */
  {0x00, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x00}, /* = */
  {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x08}, /* , */
  {0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x08}, /* ` */
  {0x1F, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1F}, /* box placeholder */
};

static int font_index(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'A' && c <= 'Z') {
    return 10 + (c - 'A');
  }
  if (c >= 'a' && c <= 'z') {
    return 10 + (c - 'a');
  }
  switch (c) {
    case ' ':
      return 36;
    case '.':
      return 37;
    case ':':
      return 38;
    case '/':
      return 39;
    case '-':
      return 40;
    case '+':
      return 41;
    case '(':
      return 42;
    case ')':
      return 43;
    case '!':
      return 44;
    case '?':
      return 45;
    case '=':
      return 46;
    case ',':
      return 47;
    case '`':
      return 48;
    default:
      return 49;
  }
}

static float clampf(float v, float lo, float hi) {
  if (v < lo) {
    return lo;
  }
  if (v > hi) {
    return hi;
  }
  return v;
}

static float minf(float a, float b) {
  return a < b ? a : b;
}

static float maxf(float a, float b) {
  return a > b ? a : b;
}

static float absf(float v) {
  return v < 0.0f ? -v : v;
}

static Vec3 v3_sub(Vec3 a, Vec3 b) {
  return vec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static Vec3 v3_cross(Vec3 a, Vec3 b) {
  return vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
              a.x * b.y - a.y * b.x);
}

static float v3_dot(Vec3 a, Vec3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

static Vec3 v3_norm(Vec3 v) {
  float len = (float)sqrt((double)(v.x * v.x + v.y * v.y + v.z * v.z));
  if (len < 1e-8f) {
    return vec3(0.0f, 1.0f, 0.0f);
  }
  return scale_vec3(v, 1.0f / len);
}

static uint32_t shade_color(uint32_t argb, float intensity) {
  int r = (int)((argb >> 16) & 0xFFu);
  int g = (int)((argb >> 8) & 0xFFu);
  int b = (int)(argb & 0xFFu);
  float t = clampf(intensity, 0.18f, 1.15f);
  r = (int)(r * t);
  g = (int)(g * t);
  b = (int)(b * t);
  if (r > 255) {
    r = 255;
  }
  if (g > 255) {
    g = 255;
  }
  if (b > 255) {
    b = 255;
  }
  return 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}

static uint32_t desaturate_color(uint32_t argb, float amount) {
  int r = (int)((argb >> 16) & 0xFFu);
  int g = (int)((argb >> 8) & 0xFFu);
  int b = (int)(argb & 0xFFu);
  int gray = (int)(0.299f * (float)r + 0.587f * (float)g + 0.114f * (float)b);
  float t = clampf(amount, 0.0f, 1.0f);
  r = (int)((float)r + ((float)gray - (float)r) * t);
  g = (int)((float)g + ((float)gray - (float)g) * t);
  b = (int)((float)b + ((float)gray - (float)b) * t);
  return 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
}

static uint32_t lerp_color(uint32_t a, uint32_t b, float t) {
  int ar = (int)((a >> 16) & 0xFFu);
  int ag = (int)((a >> 8) & 0xFFu);
  int ab = (int)(a & 0xFFu);
  int br = (int)((b >> 16) & 0xFFu);
  int bg = (int)((b >> 8) & 0xFFu);
  int bb = (int)(b & 0xFFu);
  float u = clampf(t, 0.0f, 1.0f);
  int r = (int)(ar + (br - ar) * u);
  int g = (int)(ag + (bg - ag) * u);
  int bl = (int)(ab + (bb - ab) * u);
  return 0xFF000000u | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)bl;
}

static uint32_t apply_fog_color(uint32_t color, float depth, uint32_t fogColor,
                                float fogStrength) {
  float t = (depth - g_fog_start) / g_fog_ramp;
  return lerp_color(color, fogColor, clampf(t, 0.0f, fogStrength));
}

static void set_default_fog_distance(void) {
  g_fog_start = 48.0f;
  g_fog_ramp = 165.0f;
}

static void set_night_fog_distance(void) {
  g_fog_start = 36.0f;
  g_fog_ramp = 118.0f;
}

static void set_daytime_gameplay_lighting(void) {
  g_play_ambient_base = 0.42f;
  g_play_diffuse_scale = 0.72f;
  g_play_fog_strength = 0.38f;
  g_play_fog_color = FOG_COLOR;
  g_play_light_dir = v3_norm(vec3(0.35f, 0.85f, 0.25f));
}

static void set_dim_gameplay_lighting(float brightness, uint32_t fogColor,
                                      float fogStrength) {
  float b = clampf(brightness, 0.45f, 1.0f);
  g_play_ambient_base = 0.42f * b;
  g_play_diffuse_scale = 0.72f * b;
  g_play_fog_strength = fogStrength;
  g_play_fog_color = fogColor;
  g_play_light_dir = v3_norm(vec3(0.10f, 0.88f, 0.18f));
}

static void apply_night_scene_base(void) {
  g_sky_top = 0xFF080808u;
  g_sky_mid = 0xFF121212u;
  g_sky_horizon = 0xFF2E2E2Eu;
  g_fog_color = 0xFF1A1A1Au;
  g_light_dir = v3_norm(vec3(0.10f, 0.88f, 0.18f));
  g_show_sun = 0;
  g_show_moon = 1;
  g_split_shading = 1;
}

static void get_shade_params(ShadeLayer layer, float *ambient, float *diffuse,
                             Vec3 *light, uint32_t *fogColor, float *fogStrength) {
  if (g_split_shading && layer == SHADE_GAMEPLAY) {
    *ambient = g_play_ambient_base;
    *diffuse = g_play_diffuse_scale;
    *light = g_play_light_dir;
    *fogColor = g_play_fog_color;
    *fogStrength = g_play_fog_strength;
    return;
  }
  *ambient = g_ambient_base;
  *diffuse = g_diffuse_scale;
  *light = g_light_dir;
  *fogColor = g_fog_color;
  *fogStrength = g_fog_strength;
}

static void apply_lighting_mode(LightingMode mode) {
  g_split_shading = 0;
  g_scene_desaturate = 0.0f;
  set_default_fog_distance();
  switch (mode) {
    case LIGHT_EVENING:
      g_sky_top = 0xFF1A237Eu;
      g_sky_mid = 0xFF4E342Eu;
      g_sky_horizon = 0xFF6D4C41u;
      g_fog_color = 0xFF3E2723u;
      g_light_dir = v3_norm(vec3(0.70f, 0.22f, 0.15f));
      g_ambient_base = 0.30f;
      g_diffuse_scale = 0.46f;
      g_fog_strength = 0.46f;
      g_show_sun = 1;
      g_show_moon = 0;
      g_split_shading = 1;
      set_daytime_gameplay_lighting();
      break;
    case LIGHT_NIGHT:
      set_night_fog_distance();
      apply_night_scene_base();
      g_ambient_base = 0.14f;
      g_diffuse_scale = 0.22f;
      g_fog_strength = 0.80f;
      g_scene_desaturate = 0.92f;
      set_dim_gameplay_lighting(0.72f, g_fog_color, 0.76f);
      break;
    case LIGHT_LATE_NIGHT:
      set_night_fog_distance();
      apply_night_scene_base();
      g_sky_top = 0xFF040404u;
      g_sky_mid = 0xFF0A0A0Au;
      g_sky_horizon = 0xFF181818u;
      g_fog_color = 0xFF0E0E0Eu;
      g_ambient_base = 0.10f;
      g_diffuse_scale = 0.16f;
      g_fog_strength = 0.84f;
      g_scene_desaturate = 0.96f;
      set_dim_gameplay_lighting(0.55f, g_fog_color, 0.80f);
      break;
    case LIGHT_EARLY_MORN:
      set_night_fog_distance();
      g_sky_top = 0xFF1E1E28u;
      g_sky_mid = 0xFF404050u;
      g_sky_horizon = 0xFF686878u;
      g_fog_color = 0xFF303038u;
      g_light_dir = v3_norm(vec3(0.45f, 0.55f, 0.22f));
      g_ambient_base = 0.18f;
      g_diffuse_scale = 0.30f;
      g_fog_strength = 0.76f;
      g_show_sun = 0;
      g_show_moon = 1;
      g_split_shading = 1;
      g_scene_desaturate = 0.55f;
      set_dim_gameplay_lighting(0.68f, g_fog_color, 0.72f);
      break;
    case LIGHT_MORNING:
      g_sky_top = 0xFF5C6BC0u;
      g_sky_mid = 0xFFFFB74Du;
      g_sky_horizon = 0xFFFFCC80u;
      g_fog_color = 0xFFFFE0B2u;
      g_light_dir = v3_norm(vec3(0.55f, 0.45f, 0.20f));
      g_ambient_base = 0.48f;
      g_diffuse_scale = 0.65f;
      g_fog_strength = 0.34f;
      g_show_sun = 1;
      g_show_moon = 0;
      break;
    default:
      g_sky_top = SKY_TOP;
      g_sky_mid = SKY_MID;
      g_sky_horizon = SKY_HORIZON;
      g_fog_color = FOG_COLOR;
      g_light_dir = v3_norm(vec3(0.35f, 0.85f, 0.25f));
      g_ambient_base = 0.42f;
      g_diffuse_scale = 0.72f;
      g_fog_strength = 0.38f;
      g_show_sun = 1;
      g_show_moon = 0;
      break;
  }
}

static const char *speed_mode_label(SpeedMode mode) {
  switch (mode) {
    case SPEED_HIGH:
      return "HIGH";
    case SPEED_SUPER_HIGH:
      return "SUPH";
    case SPEED_SUPER_LOW:
      return "SUPL";
    case SPEED_LOW:
      return "LOW";
    default:
      return "NORM";
  }
}

static const char *lighting_mode_label(LightingMode mode) {
  switch (mode) {
    case LIGHT_EVENING:
      return "EVEN";
    case LIGHT_NIGHT:
      return "NIGHT";
    case LIGHT_LATE_NIGHT:
      return "LATE";
    case LIGHT_EARLY_MORN:
      return "EARLY";
    case LIGHT_MORNING:
      return "MORN";
    default:
      return "DAY";
  }
}

static int hash_u32(uint32_t id) {
  id ^= id >> 16;
  id *= 0x7feb352du;
  id ^= id >> 15;
  id *= 0x846ca68bu;
  id ^= id >> 16;
  return (int)(id & 0x7fffffffu);
}

static CameraTransform create_initial_camera(const GameState *state) {
  CameraTransform cam;
  Vec3 pos = state->player.position;
  /* High behind look-down — runner sits in the lower third like Subway Surfers. */
  cam.position = vec3(pos.x * 0.9f + GAME_CONFIG.cameraOffsetX,
                      GAME_CONFIG.cameraOffsetY,
                      pos.z + GAME_CONFIG.cameraOffsetZ);
  cam.target =
      vec3(pos.x * 0.85f, 0.55f, pos.z - GAME_CONFIG.cameraLookAhead);
  cam.fov = GAME_CONFIG.cameraFov;
  return cam;
}

static CameraTransform calculate_camera(const GameState *state,
                                        const CameraTransform *previous,
                                        float deltaSeconds) {
  CameraTransform desired;
  Vec3 pos = state->player.position;
  bool boost = has_effect(state->effects, state->effectCount, POWERUP_BOOST) ||
               state->cheats.fly;
  float jumpLift = pos.y * 0.12f;
  float speedDenom;
  float speedT;
  if (jumpLift > 0.7f) {
    jumpLift = 0.7f;
  }
  speedDenom = GAME_CONFIG.maximumSpeed - GAME_CONFIG.initialSpeed;
  if (speedDenom < 1.0f) {
    speedDenom = 1.0f;
  }
  speedT = (state->speed - GAME_CONFIG.initialSpeed) / speedDenom;
  float speedFov =
      GAME_CONFIG.cameraFov +
      (GAME_CONFIG.cameraMaxSpeedFov - GAME_CONFIG.cameraFov) * speedT;
  float lanePunch =
      ((float)state->player.lane * GAME_CONFIG.laneWidth - pos.x) * 0.06f;
  float shake =
      state->cameraShake * (float)sin((double)state->elapsedSeconds * 48.0) *
      0.28f;
  float shakeY =
      state->cameraShake * (float)cos((double)state->elapsedSeconds * 37.0) *
      0.16f;
  bool gameOver = state->status.type == STATUS_GAME_OVER;
  float lag;
  float t;

  /* Keep the hero centered; slight lag on X so lane swaps feel punchy. */
  desired.position = vec3(
      pos.x * 0.92f + GAME_CONFIG.cameraOffsetX + lanePunch + shake,
      GAME_CONFIG.cameraOffsetY + pos.y * 0.12f + jumpLift + shakeY +
          (boost ? 1.2f : 0.0f) + (gameOver ? 1.8f : 0.0f),
      pos.z + GAME_CONFIG.cameraOffsetZ - (boost ? 1.6f : 0.0f) +
          (gameOver ? 2.0f : 0.0f));
  /* Aim low ahead of the runner so rails fill the frame and pitch down ~25°. */
  desired.target =
      vec3(pos.x * 0.88f + shake * 0.35f,
           0.45f + pos.y * 0.12f + (boost ? 0.7f : 0.0f),
           pos.z - GAME_CONFIG.cameraLookAhead - (boost ? 3.5f : 0.0f));
  desired.fov = boost ? GAME_CONFIG.cameraBoostFov : speedFov;

  lag = gameOver ? 4.0f : GAME_CONFIG.cameraLag;
  t = 1.0f - (float)exp((double)(-lag * deltaSeconds));
  desired.position = lerp_vec3(previous->position, desired.position, t);
  desired.target = lerp_vec3(previous->target, desired.target, t);
  desired.fov = previous->fov + (desired.fov - previous->fov) * t;
  return desired;
}

typedef struct CamBasis {
  Vec3 forward;
  Vec3 right;
  Vec3 up;
  float focal;
  float aspect;
} CamBasis;

static CamBasis make_basis(const CameraTransform *cam, int w, int h) {
  CamBasis b;
  Vec3 worldUp = vec3(0.0f, 1.0f, 0.0f);
  b.forward = v3_norm(v3_sub(cam->target, cam->position));
  b.right = v3_norm(v3_cross(b.forward, worldUp));
  /* If looking nearly straight up/down, fall back. */
  if (absf(v3_dot(b.forward, worldUp)) > 0.999f) {
    b.right = vec3(1.0f, 0.0f, 0.0f);
  }
  b.up = v3_cross(b.right, b.forward);
  b.focal = 1.0f / tanf(cam->fov * (float)M_PI / 360.0f);
  b.aspect = (h > 0) ? ((float)w / (float)h) : 1.0f;
  return b;
}

#define NEAR_CLIP 0.2f

typedef struct ViewVert {
  float x, y, z;
} ViewVert;

static ViewVert world_to_view(Vec3 world, const CameraTransform *cam,
                             const CamBasis *b) {
  ViewVert v;
  Vec3 rel = v3_sub(world, cam->position);
  v.x = v3_dot(rel, b->right);
  v.y = v3_dot(rel, b->up);
  v.z = v3_dot(rel, b->forward);
  return v;
}

/* Push look-center upward so the runner sits in the lower third (SS framing). */
#define CAM_FRAME_Y 0.62f

static ProjVert project_view(ViewVert v, const CamBasis *b, int w, int h) {
  ProjVert out;
  float nx, ny;
  out.valid = 0;
  out.x = 0.0f;
  out.y = 0.0f;
  out.z = v.z;
  if (v.z < NEAR_CLIP * 0.5f) {
    return out;
  }
  nx = (v.x / v.z) * b->focal / b->aspect;
  ny = (v.y / v.z) * b->focal;
  out.x = (nx * 0.5f + 0.5f) * (float)w;
  out.y = (-ny * 0.5f + CAM_FRAME_Y) * (float)h;
  out.valid = 1;
  return out;
}

static ViewVert lerp_view(ViewVert a, ViewVert b, float t) {
  ViewVert r;
  r.x = a.x + (b.x - a.x) * t;
  r.y = a.y + (b.y - a.y) * t;
  r.z = a.z + (b.z - a.z) * t;
  return r;
}

/* Clip convex polygon against view-space near plane. out must hold >= n+1. */
static int clip_poly_near(const ViewVert *in, int n, ViewVert *out) {
  int count = 0;
  int i;
  for (i = 0; i < n; i++) {
    ViewVert a = in[i];
    ViewVert b = in[(i + 1) % n];
    int aIn = a.z >= NEAR_CLIP;
    int bIn = b.z >= NEAR_CLIP;
    if (aIn && bIn) {
      out[count++] = b;
    } else if (aIn && !bIn) {
      float t = (NEAR_CLIP - a.z) / (b.z - a.z);
      out[count++] = lerp_view(a, b, t);
    } else if (!aIn && bIn) {
      float t = (NEAR_CLIP - a.z) / (b.z - a.z);
      out[count++] = lerp_view(a, b, t);
      out[count++] = b;
    }
  }
  return count;
}

static void ensure_zbuf(int w, int h) {
  if (g_zbuf != NULL && g_zbuf_w == w && g_zbuf_h == h) {
    return;
  }
  if (g_zbuf != NULL) {
    free(g_zbuf);
  }
  g_zbuf = (float *)malloc((size_t)w * (size_t)h * sizeof(float));
  g_zbuf_w = w;
  g_zbuf_h = h;
}

static void clear_framebuffer(Framebuffer *fb) {
  int x, y;
  int n = fb->width * fb->height;
  int i;
  for (y = 0; y < fb->height; y++) {
    float t = (float)y / (float)(fb->height > 1 ? fb->height - 1 : 1);
    /* Subway Surfers noon sky: deep blue → cyan → warm horizon haze. */
    float curve = t * t * (3.0f - 2.0f * t);
    uint32_t row;
    if (curve < 0.55f) {
      row = lerp_color(g_sky_top, g_sky_mid, curve / 0.55f);
    } else {
      row = lerp_color(g_sky_mid, g_sky_horizon, (curve - 0.55f) / 0.45f);
    }
    uint32_t *line = fb->pixels + y * fb->width;
    for (x = 0; x < fb->width; x++) {
      line[x] = row;
    }
  }
  if (g_zbuf != NULL) {
    for (i = 0; i < n; i++) {
      g_zbuf[i] = 1e30f;
    }
  }
}

static void put_pixel(Framebuffer *fb, int x, int y, float z, uint32_t color) {
  int idx;
  if (x < 0 || y < 0 || x >= fb->width || y >= fb->height) {
    return;
  }
  idx = y * fb->width + x;
  if (z >= g_zbuf[idx]) {
    return;
  }
  g_zbuf[idx] = z;
  fb->pixels[idx] = color;
}

static void put_pixel_hud(Framebuffer *fb, int x, int y, uint32_t color) {
  if (x < 0 || y < 0 || x >= fb->width || y >= fb->height) {
    return;
  }
  fb->pixels[y * fb->width + x] = color;
}

static void fill_triangle(Framebuffer *fb, ProjVert a, ProjVert b, ProjVert c,
                          uint32_t color) {
  float minxf, maxxf, minyf, maxyf;
  int minx, maxx, miny, maxy;
  int x, y;
  float area;
  float invA;

  if (!a.valid || !b.valid || !c.valid) {
    return;
  }

  area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
  if (absf(area) < 1e-4f) {
    return;
  }
  invA = 1.0f / area;

  minxf = minf(a.x, minf(b.x, c.x));
  maxxf = maxf(a.x, maxf(b.x, c.x));
  minyf = minf(a.y, minf(b.y, c.y));
  maxyf = maxf(a.y, maxf(b.y, c.y));

  minx = (int)floorf(minxf);
  maxx = (int)ceilf(maxxf);
  miny = (int)floorf(minyf);
  maxy = (int)ceilf(maxyf);
  if (minx < 0) {
    minx = 0;
  }
  if (miny < 0) {
    miny = 0;
  }
  if (maxx >= fb->width) {
    maxx = fb->width - 1;
  }
  if (maxy >= fb->height) {
    maxy = fb->height - 1;
  }

  for (y = miny; y <= maxy; y++) {
    for (x = minx; x <= maxx; x++) {
      float px = (float)x + 0.5f;
      float py = (float)y + 0.5f;
      float w0 = ((b.x - px) * (c.y - py) - (b.y - py) * (c.x - px)) * invA;
      float w1 = ((c.x - px) * (a.y - py) - (c.y - py) * (a.x - px)) * invA;
      float w2 = 1.0f - w0 - w1;
      float z;
      if (w0 < 0.0f || w1 < 0.0f || w2 < 0.0f) {
        continue;
      }
      z = w0 * a.z + w1 * b.z + w2 * c.z;
      put_pixel(fb, x, y, z, color);
    }
  }
}

/* Camera-facing ellipse (used for round spinning coins). */
static void draw_billboard_disc(Framebuffer *fb, const CameraTransform *cam,
                                const CamBasis *basis, Vec3 center,
                                float worldRadius, float squashX,
                                uint32_t color, ShadeLayer layer) {
  ViewVert v;
  ViewVert edgeX;
  ViewVert edgeY;
  ProjVert p;
  ProjVert px;
  ProjVert py;
  float rx, ry, depth;
  float r2;
  int minx, maxx, miny, maxy;
  int x, y;
  uint32_t shaded;

  float ambient;
  float diffuse;
  float fogStrength;
  uint32_t fogColor;
  Vec3 light;

  if (worldRadius <= 0.0f || squashX <= 0.02f) {
    return;
  }

  get_shade_params(layer, &ambient, &diffuse, &light, &fogColor, &fogStrength);

  v = world_to_view(center, cam, basis);
  if (v.z < NEAR_CLIP) {
    return;
  }
  p = project_view(v, basis, fb->width, fb->height);
  if (!p.valid) {
    return;
  }

  edgeX = v;
  edgeX.x += worldRadius;
  edgeY = v;
  edgeY.y += worldRadius;
  px = project_view(edgeX, basis, fb->width, fb->height);
  py = project_view(edgeY, basis, fb->width, fb->height);
  if (!px.valid || !py.valid) {
    return;
  }

  rx = absf(px.x - p.x) * squashX;
  ry = absf(py.y - p.y);
  if (rx < 0.6f) {
    rx = 0.6f;
  }
  if (ry < 0.6f) {
    ry = 0.6f;
  }

  depth = v.z;
  shaded = apply_fog_color(
      shade_color(color, ambient + diffuse * 0.85f), depth, fogColor, fogStrength);

  minx = (int)floorf(p.x - rx);
  maxx = (int)ceilf(p.x + rx);
  miny = (int)floorf(p.y - ry);
  maxy = (int)ceilf(p.y + ry);
  if (minx < 0) {
    minx = 0;
  }
  if (miny < 0) {
    miny = 0;
  }
  if (maxx >= fb->width) {
    maxx = fb->width - 1;
  }
  if (maxy >= fb->height) {
    maxy = fb->height - 1;
  }

  r2 = 1.0f;
  for (y = miny; y <= maxy; y++) {
    for (x = minx; x <= maxx; x++) {
      float dx = ((float)x + 0.5f - p.x) / rx;
      float dy = ((float)y + 0.5f - p.y) / ry;
      float d2 = dx * dx + dy * dy;
      if (d2 <= r2) {
        /* Soft rim darkening near the edge */
        float edge = d2 > 0.72f ? (1.0f - (d2 - 0.72f) / 0.28f * 0.22f) : 1.0f;
        put_pixel(fb, x, y, depth, shade_color(shaded, edge));
      }
    }
  }
}

static void draw_box_layer(Framebuffer *fb, const CameraTransform *cam,
                           const CamBasis *basis, Vec3 center, Vec3 half,
                           uint32_t color, ShadeLayer layer) {
  static const int faces[6][4] = {
      {0, 1, 3, 2}, /* -Z */
      {4, 6, 7, 5}, /* +Z */
      {0, 2, 6, 4}, /* -X */
      {1, 5, 7, 3}, /* +X */
      {0, 4, 5, 1}, /* -Y */
      {2, 3, 7, 6}, /* +Y */
  };
  static const Vec3 normals[6] = {
      {0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0},
  };
  Vec3 corners[8];
  ViewVert view[8];
  float ambient;
  float diffuse;
  float fogStrength;
  uint32_t fogColor;
  Vec3 light;
  int i, f;

  get_shade_params(layer, &ambient, &diffuse, &light, &fogColor, &fogStrength);
  if (layer == SHADE_SCENE && g_scene_desaturate > 0.0f) {
    color = desaturate_color(color, g_scene_desaturate);
  }

  corners[0] = vec3(center.x - half.x, center.y - half.y, center.z - half.z);
  corners[1] = vec3(center.x + half.x, center.y - half.y, center.z - half.z);
  corners[2] = vec3(center.x - half.x, center.y + half.y, center.z - half.z);
  corners[3] = vec3(center.x + half.x, center.y + half.y, center.z - half.z);
  corners[4] = vec3(center.x - half.x, center.y - half.y, center.z + half.z);
  corners[5] = vec3(center.x + half.x, center.y - half.y, center.z + half.z);
  corners[6] = vec3(center.x - half.x, center.y + half.y, center.z + half.z);
  corners[7] = vec3(center.x + half.x, center.y + half.y, center.z + half.z);

  for (i = 0; i < 8; i++) {
    view[i] = world_to_view(corners[i], cam, basis);
  }

  for (f = 0; f < 6; f++) {
    Vec3 n = normals[f];
    Vec3 faceCenter =
        vec3(center.x + n.x * half.x, center.y + n.y * half.y,
             center.z + n.z * half.z);
    Vec3 toCam = v3_sub(cam->position, faceCenter);
    float facing = v3_dot(n, toCam);
    float intensity;
    uint32_t shaded;
    ViewVert poly[4];
    ViewVert clipped[8];
    ProjVert proj[8];
    int nc;
    int t;

    if (facing <= 0.0f) {
      continue;
    }
    intensity = ambient + diffuse * maxf(0.0f, v3_dot(n, light));
    shaded = shade_color(color, intensity);
    {
      Vec3 delta = v3_sub(faceCenter, cam->position);
      float depth =
          (float)sqrt((double)(delta.x * delta.x + delta.y * delta.y +
                               delta.z * delta.z));
      shaded = apply_fog_color(shaded, depth, fogColor, fogStrength);
    }

    poly[0] = view[faces[f][0]];
    poly[1] = view[faces[f][1]];
    poly[2] = view[faces[f][2]];
    poly[3] = view[faces[f][3]];
    nc = clip_poly_near(poly, 4, clipped);
    if (nc < 3) {
      continue;
    }
    for (i = 0; i < nc; i++) {
      proj[i] = project_view(clipped[i], basis, fb->width, fb->height);
      if (!proj[i].valid) {
        nc = 0;
        break;
      }
    }
    if (nc < 3) {
      continue;
    }
    for (t = 1; t < nc - 1; t++) {
      fill_triangle(fb, proj[0], proj[t], proj[t + 1], shaded);
    }
  }
}

static void draw_box(Framebuffer *fb, const CameraTransform *cam,
                     const CamBasis *basis, Vec3 center, Vec3 half,
                     uint32_t color) {
  draw_box_layer(fb, cam, basis, center, half, color, SHADE_GAMEPLAY);
}

static void draw_box_scene(Framebuffer *fb, const CameraTransform *cam,
                           const CamBasis *basis, Vec3 center, Vec3 half,
                           uint32_t color) {
  draw_box_layer(fb, cam, basis, center, half, color, SHADE_SCENE);
}

static void draw_building(Framebuffer *fb, const CameraTransform *cam,
                          const CamBasis *basis, float side, float z,
                          int seed) {
  static const float heights[] = {9.5f, 14.5f, 7.2f, 11.0f, 17.0f};
  static const float widths[] = {4.8f, 3.6f, 6.8f, 2.8f, 5.2f};
  static const float depths[] = {5.5f, 5.0f, 5.8f, 4.8f, 5.4f};
  int shape = ((seed % 5) + 5) % 5;
  int seedPos = (seed < 0) ? -seed : seed;
  float h = heights[shape] * (0.88f + (float)(seedPos % 3) * 0.08f);
  float w = widths[shape];
  float d = depths[shape];
  float x = side * (9.2f + (float)(seedPos % 2) * 0.45f);
  float baseY = h * 0.5f;
  uint32_t facade = BUILDING_PALETTE[seedPos % 9];
  uint32_t accent = (seedPos % 3 == 0)   ? COL_BUILDING_ACCENT
                    : (seedPos % 3 == 1) ? COL_BUILDING_ACCENT_COOL
                                         : COL_BUILDING_ACCENT_WARM;
  int band;
  int win;

  draw_box_scene(fb, cam, basis, vec3(x, baseY, z), vec3(w * 0.5f, h * 0.5f, d * 0.5f),
           facade);
  for (band = 0; band < 5; band++) {
    float by = 1.4f + (float)band * (shape == 1 || shape == 4 ? 2.5f : 1.75f);
    if (by > h - 0.8f) {
      break;
    }
    draw_box_scene(fb, cam, basis, vec3(x, by, z),
             vec3(w * 0.46f, 0.18f, d * 0.46f), accent);
    for (win = 0; win < 3; win++) {
      float wx = x - w * 0.28f + (float)win * (w * 0.28f);
      draw_box_scene(fb, cam, basis, vec3(wx, by, z + side * d * 0.48f),
               vec3(0.22f, 0.28f, 0.05f),
               shade_color(COL_TRAIN_WINDOW, 0.95f + (float)(win % 2) * 0.15f));
    }
  }
  if (seedPos % 2 == 0) {
    draw_box_scene(fb, cam, basis, vec3(x + side * 0.8f, h + 0.6f, z),
             vec3(0.55f, 0.7f, 0.55f), COL_WALL_TRIM);
  }
  if (seedPos % 3 == 0) {
    draw_box_scene(fb, cam, basis, vec3(x + side * -1.5f, 2.5f, z),
             vec3(1.4f, 0.1f, 0.7f), COL_AWNING);
  }
  if (seedPos % 4 == 0) {
    draw_box_scene(fb, cam, basis, vec3(x, h + 0.05f, z),
             vec3(w * 0.48f, 0.08f, d * 0.48f), accent);
  }
}

/* Keep a repeating Z coordinate locked to the camera so props never pop. */
static float wrap_z_near_camera(float preferredZ, float camZ, float nearZ,
                                float span) {
  float z = preferredZ;
  if (span < 1.0f) {
    return preferredZ;
  }
  while (z > camZ + nearZ) {
    z -= span;
  }
  while (z < camZ + nearZ - span) {
    z += span;
  }
  return z;
}

static void draw_sky_props(Framebuffer *fb, const CameraTransform *cam,
                           const CamBasis *basis, const GameState *state) {
  const float cloudSpan = 176.0f;
  const float skylineSpan = 160.0f;
  float camZ = cam->position.z;
  float camX = cam->position.x;
  float scroll = state->player.position.z * 0.42f;
  int c;
  int i;
  int side;

  /* Sun or moon in the portrait sky. */
  if (g_show_sun) {
    draw_box_scene(fb, cam, basis, vec3(camX + 10.0f, 22.0f, camZ - 48.0f),
             vec3(2.8f, 2.8f, 0.4f), COL_SUN);
    draw_box_scene(fb, cam, basis, vec3(camX + 10.0f, 22.0f, camZ - 47.5f),
             vec3(4.4f, 4.4f, 0.2f), COL_SUN_GLOW);
  }
  if (g_show_moon) {
    draw_box_scene(fb, cam, basis, vec3(camX + 10.0f, 20.0f, camZ - 48.0f),
             vec3(2.2f, 2.2f, 0.35f), 0xFFE8E8E8u);
    draw_box_scene(fb, cam, basis, vec3(camX + 10.0f, 20.0f, camZ - 47.6f),
             vec3(3.6f, 3.6f, 0.18f), 0xFF8A8A8Au);
  }

  for (c = 0; c < 8; c++) {
    float base = scroll - (float)c * 22.0f - 30.0f;
    float cz = wrap_z_near_camera(base, camZ, -20.0f, cloudSpan);
    float cx = ((float)(c % 5) - 2.0f) * 10.0f + state->player.position.x * 0.05f;
    float cy = 15.0f + (float)(c % 3) * 2.0f;
    float sx = 2.2f + (float)(c % 3) * 0.7f;
    uint32_t cloudCol = g_show_moon ? 0xFF3A3A3Au : COL_CLOUD;
    draw_box_scene(fb, cam, basis, vec3(cx, cy, cz), vec3(sx, 0.7f, 1.0f), cloudCol);
    draw_box_scene(fb, cam, basis, vec3(cx - sx * 0.55f, cy - 0.15f, cz),
             vec3(sx * 0.55f, 0.55f, 0.85f), cloudCol);
    draw_box_scene(fb, cam, basis, vec3(cx + sx * 0.5f, cy + 0.1f, cz),
             vec3(sx * 0.45f, 0.5f, 0.8f), cloudCol);
  }

  for (i = 0; i < 10; i++) {
    for (side = -1; side <= 1; side += 2) {
      float sx = (float)side;
      float base = scroll - (float)i * 16.0f - 24.0f;
      float cz = wrap_z_near_camera(base, camZ, -18.0f, skylineSpan);
      uint32_t facade = BUILDING_PALETTE[(i + (side > 0 ? 4 : 0)) % 9];
      float tall = (i % 3 == 0) ? 1.55f : 1.15f + (float)(i % 4) * 0.12f;
      float h = 8.0f * tall;
      draw_box_scene(fb, cam, basis,
               vec3(sx * (11.2f + (float)(i % 4) * 0.9f),
                    4.0f + (float)(i % 5) * 0.7f, cz),
               vec3(2.2f, h * 0.5f, 3.0f), facade);
    }
  }
}

static void draw_ground(Framebuffer *fb, const CameraTransform *cam,
                        const CamBasis *basis, const GameState *state) {
  float laneW = GAME_CONFIG.laneWidth;
  const float spacing = 2.0f;
  const float stripLen = 4.0f;
  const float buildingStep = 12.0f;
  const float billboardStep = 16.0f;
  float halfLen = stripLen * 0.5f;
  float gridZ;
  float decorStart;
  float bz;
  int strip;
  int laneIdx;
  int side;
  int s;
  static const float LANE_DIRS[3] = {-1.0f, 0.0f, 1.0f};
  (void)state;

  /* Lock repeating track pieces to world Z (stripLen grid, no sub-snapping). */
  gridZ = (float)floor((double)(cam->position.z / stripLen)) * stripLen;

  for (strip = 0; strip < 42; strip++) {
    float z0 = gridZ - (float)strip * stripLen;
    float zMid = z0 - halfLen;

    draw_box(fb, cam, basis, vec3(0.0f, -0.14f, zMid),
             vec3(5.1f, 0.14f, halfLen), COL_TRACK);
    draw_box(fb, cam, basis, vec3(0.0f, -0.02f, zMid),
             vec3(3.9f, 0.04f, halfLen), COL_TRACK_CENTER);

    for (side = -1; side <= 1; side += 2) {
      float sx = (float)side;
      draw_box_scene(fb, cam, basis, vec3(sx * 5.85f, 0.22f, zMid),
               vec3(1.7f, 0.35f, halfLen), COL_PLATFORM);
      draw_box_scene(fb, cam, basis, vec3(sx * 5.85f, 0.58f, zMid),
               vec3(1.675f, 0.04f, halfLen), COL_PLATFORM_TOP);
      draw_box_scene(fb, cam, basis, vec3(sx * 4.35f, 0.62f, zMid),
               vec3(0.14f, 0.07f, halfLen), COL_PLATFORM_EDGE);
      draw_box_scene(fb, cam, basis, vec3(sx * 4.55f, 0.52f, zMid),
               vec3(0.08f, 0.05f, halfLen), COL_PLATFORM_EDGE);
      draw_box_scene(fb, cam, basis, vec3(sx * 7.35f, 2.0f, zMid),
               vec3(0.225f, 2.1f, halfLen * 0.98f), COL_WALL);
      draw_box_scene(fb, cam, basis, vec3(sx * 7.35f, 0.65f, zMid),
               vec3(0.24f, 0.14f, halfLen * 0.98f), COL_WALL_TRIM);
      draw_box_scene(fb, cam, basis, vec3(sx * 7.35f, 4.05f, zMid),
               vec3(0.28f, 0.11f, halfLen * 0.98f), COL_WALL_CAP);
    }

    for (laneIdx = 0; laneIdx < 3; laneIdx++) {
      float x = LANE_DIRS[laneIdx] * laneW;
      draw_box(fb, cam, basis, vec3(x, -0.01f, zMid),
               vec3(1.0f, 0.05f, halfLen), COL_BALLAST);
      draw_box(fb, cam, basis, vec3(x - 0.62f, 0.08f, zMid),
               vec3(0.06f, 0.09f, halfLen), COL_RAIL);
      draw_box(fb, cam, basis, vec3(x + 0.62f, 0.08f, zMid),
               vec3(0.06f, 0.09f, halfLen), COL_RAIL);
      draw_box(fb, cam, basis, vec3(x - 0.52f, 0.04f, zMid),
               vec3(0.04f, 0.05f, halfLen), COL_RAIL);
      draw_box(fb, cam, basis, vec3(x + 0.52f, 0.04f, zMid),
               vec3(0.04f, 0.05f, halfLen), COL_RAIL);
      for (s = 0; s < 2; s++) {
        float sz = z0 - spacing * 0.5f - (float)s * spacing;
        draw_box(fb, cam, basis, vec3(x, 0.01f, sz),
                 vec3(0.825f, 0.07f, 0.18f), COL_SLEEPER);
      }
    }
  }

  /* Side city props use a fixed world grid so they never reshuffle with strip indices. */
  decorStart =
      (float)floor((double)((cam->position.z + 4.0f) / buildingStep)) * buildingStep;
  for (bz = decorStart; bz > cam->position.z - 150.0f; bz -= buildingStep) {
    int cell = (int)floor((double)(-bz / buildingStep));
    for (side = -1; side <= 1; side += 2) {
      draw_building(fb, cam, basis, (float)side, bz, cell * 11 + side * 5 + 4);
    }
  }

  decorStart =
      (float)floor((double)((cam->position.z + 4.0f) / billboardStep)) *
      billboardStep;
  for (bz = decorStart; bz > cam->position.z - 150.0f; bz -= billboardStep) {
    int cell = (int)floor((double)(-bz / billboardStep));
    for (side = -1; side <= 1; side += 2) {
      float sx = (float)side;
      uint32_t board =
          ((cell + side) & 1) == 0 ? COL_BILLBOARD : COL_BILLBOARD_ALT;
      draw_box_scene(fb, cam, basis, vec3(sx * 7.55f, 2.35f, bz),
               vec3(0.06f, 1.0f, 1.1f), COL_BILLBOARD_FRAME);
      draw_box_scene(fb, cam, basis, vec3(sx * 7.62f, 2.35f, bz),
               vec3(0.05f, 0.9f, 0.95f), board);
    }
  }
}

static void draw_player(Framebuffer *fb, const CameraTransform *cam,
                        const CamBasis *basis, const GameState *state) {
  const float S = 1.48f;
  const PlayerState *p = &state->player;
  float bob = 0.0f;
  float py;
  float bodyH;
  float armSwing = 0.0f;
  float legSwing = 0.0f;
  float px = p->position.x;
  float pz = p->position.z;
  uint32_t hoodie = COL_PLAYER;
  uint32_t vest = COL_PLAYER_VEST;
  uint32_t pants = COL_PLAYER_PANTS;
  bool sliding = player_is_sliding(p);
  bool recovering = player_is_board_recovering(p);
  bool invincible =
      has_effect(state->effects, state->effectCount, POWERUP_INVINCIBLE) ||
      state->cheats.immortal;
  bool boost = has_effect(state->effects, state->effectCount, POWERUP_BOOST) ||
               state->cheats.fly;
  bool groundedRun = !sliding && p->movement.type != MOVE_STUNNED &&
                     p->movement.type != MOVE_JUMPING &&
                     p->movement.type != MOVE_FALLING;
  int streak;

  if (recovering && ((int)(state->elapsedSeconds * 14.0f) & 1) == 0) {
    return;
  }

  if (groundedRun) {
    float phase = state->elapsedSeconds * (11.0f + state->speed * 0.4f);
    bob = absf(sinf(phase)) * 0.06f * S;
    armSwing = sinf(phase) * 0.18f * S;
    legSwing = sinf(phase) * 0.14f * S;
  }
  py = p->position.y + bob + ((boost || recovering) ? 0.12f * S : 0.0f);

  if (invincible) {
    hoodie = shade_color(COL_INVINCIBLE, 0.55f);
    vest = COL_INVINCIBLE;
  } else if (boost || recovering) {
    hoodie = shade_color(COL_BOOST, 0.65f);
    vest = COL_BOOST;
  } else if (sliding) {
    hoodie = shade_color(COL_PLAYER, 0.92f);
    vest = shade_color(COL_PLAYER_VEST, 0.9f);
  }

  if (boost || recovering) {
    for (streak = 0; streak < 4; streak++) {
      float back = (0.55f + (float)streak * 0.45f) * S;
      float fade = 1.0f - (float)streak * 0.18f;
      draw_box(fb, cam, basis,
               vec3(px, py + 0.7f * S, pz + back),
               vec3(0.08f * S, (0.45f - (float)streak * 0.06f) * S, 0.18f * S),
               shade_color(COL_BOARD_GLOW, fade));
    }
  }

  bodyH = (sliding ? 0.42f : 0.62f) * S;

  /* Legs — light blue jeans */
  draw_box(fb, cam, basis,
           vec3(px - 0.16f * S,
                py + (sliding ? 0.14f : 0.3f) * S - legSwing * 0.3f,
                pz + legSwing * 0.4f),
           vec3(0.12f * S, 0.26f * S, 0.12f * S), pants);
  draw_box(fb, cam, basis,
           vec3(px + 0.16f * S,
                py + (sliding ? 0.14f : 0.3f) * S + legSwing * 0.3f,
                pz - legSwing * 0.4f),
           vec3(0.12f * S, 0.26f * S, 0.12f * S), pants);

  /* Green/red sneakers */
  draw_box(fb, cam, basis,
           vec3(px - 0.16f * S, py + 0.05f * S,
                pz + 0.06f * S + legSwing * 0.4f),
           vec3(0.14f * S, 0.07f * S, 0.18f * S), COL_PLAYER_SHOE);
  draw_box(fb, cam, basis,
           vec3(px + 0.16f * S, py + 0.05f * S,
                pz + 0.06f * S - legSwing * 0.4f),
           vec3(0.14f * S, 0.07f * S, 0.18f * S), COL_PLAYER_SHOE);
  draw_box(fb, cam, basis,
           vec3(px - 0.16f * S, py + 0.06f * S,
                pz + 0.14f * S + legSwing * 0.4f),
           vec3(0.1f * S, 0.04f * S, 0.06f * S), COL_PLAYER_SHOE_ACCENT);
  draw_box(fb, cam, basis,
           vec3(px + 0.16f * S, py + 0.06f * S,
                pz + 0.14f * S - legSwing * 0.4f),
           vec3(0.1f * S, 0.04f * S, 0.06f * S), COL_PLAYER_SHOE_ACCENT);

  /* Torso — white hoodie */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.38f : 0.82f) * S, pz),
           vec3(0.34f * S, bodyH * 0.5f, 0.26f * S), hoodie);
  /* Light blue denim vest */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.42f : 0.86f) * S, pz + 0.04f * S),
           vec3(0.3f * S, bodyH * 0.42f, 0.22f * S), vest);
  /* Red undershirt peek at collar */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.58f : 1.08f) * S, pz + 0.06f * S),
           vec3(0.12f * S, 0.05f * S, 0.1f * S), COL_PLAYER_SHIRT);

  /* Red spray-can backpack */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.44f : 0.9f) * S, pz - 0.3f * S),
           vec3(0.24f * S, 0.28f * S, 0.14f * S), COL_PLAYER_PACK);
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.52f : 0.98f) * S, pz - 0.36f * S),
           vec3(0.1f * S, 0.12f * S, 0.08f * S), shade_color(COL_PLAYER_PACK, 1.2f));

  /* Arms — hoodie sleeves */
  draw_box(fb, cam, basis,
           vec3(px - 0.44f * S,
                py + (sliding ? 0.4f : 0.84f) * S + armSwing, pz),
           vec3(0.11f * S, 0.32f * S, 0.11f * S), hoodie);
  draw_box(fb, cam, basis,
           vec3(px + 0.44f * S,
                py + (sliding ? 0.4f : 0.84f) * S - armSwing, pz),
           vec3(0.11f * S, 0.32f * S, 0.11f * S), hoodie);

  /* Head — cartoon proportions, skin + brown hair under cap */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.78f : 1.4f) * S, pz),
           vec3(0.28f * S, 0.28f * S, 0.26f * S), COL_PLAYER_SKIN);
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 0.92f : 1.56f) * S, pz - 0.04f * S),
           vec3(0.22f * S, 0.1f * S, 0.2f * S), COL_PLAYER_HAIR);
  /* Red cap brim */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 1.02f : 1.68f) * S, pz + 0.04f * S),
           vec3(0.3f * S, 0.06f * S, 0.28f * S), COL_PLAYER_CAP);
  /* White cap front panel ("Sub Surf" area) */
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 1.06f : 1.72f) * S, pz + 0.12f * S),
           vec3(0.18f * S, 0.12f * S, 0.06f * S), COL_PLAYER_CAP_FRONT);
  draw_box(fb, cam, basis,
           vec3(px, py + (sliding ? 1.04f : 1.7f) * S, pz + 0.16f * S),
           vec3(0.1f * S, 0.04f * S, 0.02f * S), COL_PLAYER_SHIRT);

  if (boost || recovering) {
    draw_box(fb, cam, basis, vec3(px, py + 0.07f * S, pz),
             vec3(0.42f * S, 0.06f * S, 0.82f * S), COL_BOARD);
    draw_box(fb, cam, basis,
             vec3(px, py + 0.12f * S, pz - 0.15f * S),
             vec3(0.22f * S, 0.03f * S, 0.28f * S), COL_BOARD_GLOW);
  }
}

static uint32_t powerup_color(PowerUpType t) {
  switch (t) {
    case POWERUP_MAGNET:
      return COL_MAGNET;
    case POWERUP_MULTIPLIER:
      return COL_MULTIPLIER;
    case POWERUP_INVINCIBLE:
      return COL_INVINCIBLE;
    case POWERUP_BOOST:
      return COL_BOOST;
  }
  return COL_MAGNET;
}

static void draw_train_car(Framebuffer *fb, const CameraTransform *cam,
                           const CamBasis *basis, float x, float centerZ,
                           float halfW, float halfH, float halfCar, float bodyY,
                           uint32_t body, uint32_t accent, uint32_t roof,
                           int isLead) {
  float wz;
  int win;

  /* Main car body */
  draw_box(fb, cam, basis, vec3(x, bodyY, centerZ),
           vec3(halfW, halfH, halfCar), body);

  /* Dark roof panel */
  draw_box(fb, cam, basis, vec3(x, bodyY + halfH + 0.06f, centerZ),
           vec3(halfW * 0.92f, 0.08f, halfCar * 0.94f), roof);

  /* SS-style horizontal stripe band */
  draw_box(fb, cam, basis, vec3(x, bodyY + halfH * 0.22f, centerZ),
           vec3(halfW * 1.03f, 0.16f, halfCar * 0.98f), accent);
  draw_box(fb, cam, basis, vec3(x, bodyY - halfH * 0.35f, centerZ),
           vec3(halfW * 1.02f, 0.1f, halfCar * 0.98f), accent);
  draw_box(fb, cam, basis, vec3(x, bodyY + halfH * 0.02f, centerZ),
           vec3(halfW * 1.04f, 0.05f, halfCar * 0.92f),
           shade_color(accent, 1.18f));

  /* Undercarriage skirt */
  draw_box(fb, cam, basis, vec3(x, bodyY - halfH - 0.1f, centerZ),
           vec3(halfW * 0.88f, 0.12f, halfCar * 0.82f), COL_TRAIN_METAL);

  /* Side windows — three per car like metro trains */
  for (win = 0; win < 3; win++) {
    float wzOff = -halfCar * 0.55f + (float)win * halfCar * 0.55f;
    draw_box(fb, cam, basis,
             vec3(x - halfW - 0.02f, bodyY + 0.28f, centerZ + wzOff),
             vec3(0.04f, 0.32f, 0.38f), COL_TRAIN_WINDOW);
    draw_box(fb, cam, basis,
             vec3(x + halfW + 0.02f, bodyY + 0.28f, centerZ + wzOff),
             vec3(0.04f, 0.32f, 0.38f), COL_TRAIN_WINDOW);
    draw_box(fb, cam, basis,
             vec3(x - halfW - 0.03f, bodyY + 0.48f, centerZ + wzOff),
             vec3(0.03f, 0.05f, 0.36f), shade_color(COL_TRAIN_WINDOW, 1.2f));
    draw_box(fb, cam, basis,
             vec3(x + halfW + 0.03f, bodyY + 0.48f, centerZ + wzOff),
             vec3(0.03f, 0.05f, 0.36f), shade_color(COL_TRAIN_WINDOW, 1.2f));
  }

  /* Door panels between windows */
  draw_box(fb, cam, basis, vec3(x - halfW - 0.02f, bodyY - 0.1f, centerZ),
           vec3(0.04f, 0.48f, 0.42f), shade_color(body, 0.82f));
  draw_box(fb, cam, basis, vec3(x + halfW + 0.02f, bodyY - 0.1f, centerZ),
           vec3(0.04f, 0.48f, 0.42f), shade_color(body, 0.82f));

  /* Wheels */
  for (wz = -1.0f; wz <= 1.0f; wz += 2.0f) {
    draw_box(fb, cam, basis,
             vec3(x - halfW * 0.72f, bodyY - halfH - 0.14f,
                  centerZ + wz * halfCar * 0.62f),
             vec3(0.13f, 0.2f, 0.13f), COL_TRAIN_WHEEL);
    draw_box(fb, cam, basis,
             vec3(x + halfW * 0.72f, bodyY - halfH - 0.14f,
                  centerZ + wz * halfCar * 0.62f),
             vec3(0.13f, 0.2f, 0.13f), COL_TRAIN_WHEEL);
  }

  if (isLead) {
    /* Rounded nose — stacked boxes for SS metro front */
    draw_box(fb, cam, basis,
             vec3(x, bodyY + 0.08f, centerZ + halfCar + 0.55f),
             vec3(halfW * 0.92f, halfH * 0.88f, 0.35f), body);
    draw_box(fb, cam, basis,
             vec3(x, bodyY + 0.12f, centerZ + halfCar + 0.82f),
             vec3(halfW * 0.72f, halfH * 0.72f, 0.28f), body);
    draw_box(fb, cam, basis,
             vec3(x, bodyY + 0.15f, centerZ + halfCar + 1.0f),
             vec3(halfW * 0.48f, halfH * 0.55f, 0.18f), body);
    /* Large front windshield */
    draw_box(fb, cam, basis,
             vec3(x, bodyY + 0.42f, centerZ + halfCar + 0.88f),
             vec3(halfW * 0.62f, halfH * 0.38f, 0.08f), COL_TRAIN_WINDOW);
    draw_box(fb, cam, basis,
             vec3(x, bodyY + 0.58f, centerZ + halfCar + 0.92f),
             vec3(halfW * 0.5f, 0.06f, 0.06f), accent);
    /* Headlights */
    draw_box(fb, cam, basis,
             vec3(x - halfW * 0.55f, bodyY - 0.15f, centerZ + halfCar + 0.95f),
             vec3(0.16f, 0.12f, 0.08f), COL_TRAIN_LIGHT);
    draw_box(fb, cam, basis,
             vec3(x + halfW * 0.55f, bodyY - 0.15f, centerZ + halfCar + 0.95f),
             vec3(0.16f, 0.12f, 0.08f), COL_TRAIN_LIGHT);
    /* Pantograph on lead car */
    draw_box(fb, cam, basis,
             vec3(x, bodyY + halfH + 0.22f, centerZ + halfCar * 0.2f),
             vec3(0.06f, 0.14f, 0.06f), COL_TRAIN_METAL);
    draw_box(fb, cam, basis,
             vec3(x, bodyY + halfH + 0.32f, centerZ + halfCar * 0.2f),
             vec3(0.18f, 0.04f, 0.04f), COL_TRAIN_METAL);
  } else {
    /* Coupler between cars */
    draw_box(fb, cam, basis,
             vec3(x, bodyY - 0.3f, centerZ + halfCar + 0.18f),
             vec3(0.14f, 0.1f, 0.16f), COL_TRAIN_METAL);
  }
}

/* Full-height crossing gate — yellow/black hazard stripes like Subway Surfers. */
static void draw_crossing_barrier(Framebuffer *fb, const CameraTransform *cam,
                                  const CamBasis *basis, Vec3 center,
                                  Vec3 half) {
  float postX = half.x - 0.06f;
  int stripe;
  float baseY = center.y - half.y + 0.04f;

  /* Weighted base plate */
  draw_box(fb, cam, basis, vec3(center.x, baseY, center.z),
           vec3(half.x * 0.98f, 0.06f, half.z * 1.1f), COL_BARRIER_METAL);

  /* Side posts */
  draw_box(fb, cam, basis, vec3(center.x - postX, center.y, center.z),
           vec3(0.08f, half.y * 0.92f, 0.08f), COL_BARRIER_METAL);
  draw_box(fb, cam, basis, vec3(center.x + postX, center.y, center.z),
           vec3(0.08f, half.y * 0.92f, 0.08f), COL_BARRIER_METAL);

  /* Red warning lights on posts */
  draw_box(fb, cam, basis,
           vec3(center.x - postX, center.y + half.y * 0.75f, center.z),
           vec3(0.1f, 0.08f, 0.1f), COL_BARRIER_LIGHT);
  draw_box(fb, cam, basis,
           vec3(center.x + postX, center.y + half.y * 0.75f, center.z),
           vec3(0.1f, 0.08f, 0.1f), COL_BARRIER_LIGHT);

  /* Main gate panel — alternating stripes only (no overlapping base layer). */
  {
    const int stripeCount = 5;
    float panelHalfY = half.y * 0.88f;
    float panelHalfZ = half.z * 0.72f;
    float stripeH = (panelHalfY * 2.0f) / (float)stripeCount;
    float faceZ = center.z + panelHalfZ * 0.08f;

    for (stripe = 0; stripe < stripeCount; stripe++) {
      float sy = center.y - panelHalfY + stripeH * 0.5f + (float)stripe * stripeH;
      draw_box(fb, cam, basis, vec3(center.x, sy, faceZ),
               vec3(half.x * 0.94f, stripeH * 0.46f, panelHalfZ * 0.98f),
               (stripe % 2 == 0) ? COL_BARRIER : COL_BARRIER_ACCENT);
    }
  }

  /* Top crossbar */
  draw_box(fb, cam, basis,
           vec3(center.x, center.y + half.y * 0.88f, center.z),
           vec3(half.x * 1.02f, 0.07f, half.z * 0.8f), COL_BARRIER_METAL);
}

/* Wooden crate with plank texture and X-brace. */
static void draw_wooden_crate(Framebuffer *fb, const CameraTransform *cam,
                              const CamBasis *basis, Vec3 center, Vec3 half) {
  int plank;

  draw_box(fb, cam, basis, center, half, COL_CRATE);

  /* Horizontal plank lines */
  for (plank = 0; plank < 3; plank++) {
    float py = center.y - half.y * 0.55f + (float)plank * half.y * 0.55f;
    draw_box(fb, cam, basis, vec3(center.x, py, center.z + half.z * 0.52f),
             vec3(half.x * 1.02f, 0.05f, 0.04f), COL_CRATE_PLANK);
    draw_box(fb, cam, basis, vec3(center.x + half.x * 0.52f, py, center.z),
             vec3(0.04f, 0.05f, half.z * 1.02f), COL_CRATE_PLANK);
  }

  /* X-brace on front face */
  draw_box(fb, cam, basis,
           vec3(center.x - half.x * 0.28f, center.y + half.y * 0.18f,
                center.z + half.z * 0.54f),
           vec3(0.06f, half.y * 0.55f, 0.04f), COL_CRATE_STRIPE);
  draw_box(fb, cam, basis,
           vec3(center.x + half.x * 0.28f, center.y - half.y * 0.18f,
                center.z + half.z * 0.54f),
           vec3(0.06f, half.y * 0.55f, 0.04f), COL_CRATE_STRIPE);
  draw_box(fb, cam, basis,
           vec3(center.x + half.x * 0.28f, center.y + half.y * 0.18f,
                center.z + half.z * 0.54f),
           vec3(0.06f, half.y * 0.55f, 0.04f), COL_CRATE_STRIPE);
  draw_box(fb, cam, basis,
           vec3(center.x - half.x * 0.28f, center.y - half.y * 0.18f,
                center.z + half.z * 0.54f),
           vec3(0.06f, half.y * 0.55f, 0.04f), COL_CRATE_STRIPE);

  /* Metal corner caps */
  draw_box(fb, cam, basis,
           vec3(center.x, center.y + half.y + 0.04f, center.z + half.z * 0.7f),
           vec3(0.22f, 0.04f, 0.04f), COL_TRAIN_METAL);
}

/* Overhead duck bar — Subway Surfers-style hazard stripe beam on posts. */
static void draw_slide_bar(Framebuffer *fb, const CameraTransform *cam,
                           const CamBasis *basis, float laneX, Vec3 center,
                           Vec3 half) {
  float postX = 1.05f;
  float postTop = center.y + half.y * 0.15f;
  float beamY = center.y;
  int stripe;

  /* Support posts from ground to beam */
  draw_box(fb, cam, basis, vec3(laneX - postX, postTop * 0.5f, center.z),
           vec3(0.1f, postTop * 0.5f, 0.1f), COL_OVERHEAD_POST);
  draw_box(fb, cam, basis, vec3(laneX + postX, postTop * 0.5f, center.z),
           vec3(0.1f, postTop * 0.5f, 0.1f), COL_OVERHEAD_POST);

  /* Cross braces */
  draw_box(fb, cam, basis, vec3(laneX - postX, beamY - 0.15f, center.z),
           vec3(0.14f, 0.08f, 0.14f), COL_OVERHEAD_BRACE);
  draw_box(fb, cam, basis, vec3(laneX + postX, beamY - 0.15f, center.z),
           vec3(0.14f, 0.08f, 0.14f), COL_OVERHEAD_BRACE);

  /* Main hazard beam — alternating stripes only */
  {
    const int stripeCount = 6;
    float beamHalfX = half.x * 1.05f;
    float beamHalfY = half.y * 0.55f;
    float beamHalfZ = half.z * 0.95f;
    float stripeW = (beamHalfX * 2.0f) / (float)stripeCount;
    float faceZ = center.z + beamHalfZ * 0.06f;

    for (stripe = 0; stripe < stripeCount; stripe++) {
      float sx = laneX - beamHalfX + stripeW * 0.5f + (float)stripe * stripeW;
      draw_box(fb, cam, basis, vec3(sx, beamY, faceZ),
               vec3(stripeW * 0.46f, beamHalfY * 0.98f, beamHalfZ * 0.98f),
               (stripe % 2 == 0) ? COL_OVERHEAD : COL_OVERHEAD_STRIPE);
    }
  }

  /* Warning lights under the beam */
  draw_box(fb, cam, basis, vec3(laneX - 0.55f, beamY - half.y * 0.7f, center.z),
           vec3(0.12f, 0.08f, 0.12f), COL_OVERHEAD_LIGHT);
  draw_box(fb, cam, basis, vec3(laneX + 0.55f, beamY - half.y * 0.7f, center.z),
           vec3(0.12f, 0.08f, 0.12f), COL_OVERHEAD_LIGHT);
}

/* Low jump hurdle: two posts, striped top rail, upward chevron hint. */
static void draw_jump_hurdle(Framebuffer *fb, const CameraTransform *cam,
                             const CamBasis *basis, Vec3 center, Vec3 half,
                             float time) {
  float postX = half.x - 0.07f;
  float postHalfY = half.y * 0.88f;
  float railY = center.y + half.y - 0.05f;
  float baseY = center.y - half.y + 0.04f;
  float frontZ = center.z + half.z * 0.72f;
  float pulse = 0.82f + 0.18f * sinf(time * 6.0f + center.z * 0.4f);
  int stripe;
  uint32_t railGlow;

  /* Weighted feet */
  draw_box(fb, cam, basis, vec3(center.x, baseY, center.z),
           vec3(half.x * 0.98f, 0.05f, half.z * 1.08f), COL_HURDLE_BASE);

  /* Side posts */
  draw_box(fb, cam, basis, vec3(center.x - postX, center.y, center.z),
           vec3(0.07f, postHalfY, 0.07f), COL_HURDLE_POST);
  draw_box(fb, cam, basis, vec3(center.x + postX, center.y, center.z),
           vec3(0.07f, postHalfY, 0.07f), COL_HURDLE_POST);

  /* Post caps */
  draw_box(fb, cam, basis,
           vec3(center.x - postX, center.y + postHalfY + 0.03f, center.z),
           vec3(0.09f, 0.04f, 0.09f), COL_HURDLE_POST_CAP);
  draw_box(fb, cam, basis,
           vec3(center.x + postX, center.y + postHalfY + 0.03f, center.z),
           vec3(0.09f, 0.04f, 0.09f), COL_HURDLE_POST_CAP);

  /* Striped top rail — alternating segments, no overlapping base */
  {
    const int stripeCount = 5;
    float railHalfX = half.x * 1.06f;
    float railHalfZ = half.z * 0.82f;
    float stripeW = (railHalfX * 2.0f) / (float)stripeCount;
    float faceZ = center.z + railHalfZ * 0.08f;

    for (stripe = 0; stripe < stripeCount; stripe++) {
      float sx = center.x - railHalfX + stripeW * 0.5f + (float)stripe * stripeW;
      draw_box(fb, cam, basis, vec3(sx, railY, faceZ),
               vec3(stripeW * 0.46f, 0.065f, railHalfZ * 0.98f),
               (stripe % 2 == 0) ? COL_HURDLE_RAIL : COL_HURDLE_RAIL_STRIPE);
    }
  }

  railGlow = shade_color(COL_HURDLE_GLOW, pulse);
  draw_box(fb, cam, basis, vec3(center.x, railY + 0.08f, frontZ),
           vec3(half.x * 1.02f, 0.02f, half.z * 0.45f), railGlow);

  /* Upward chevron on the front face */
  draw_box(fb, cam, basis, vec3(center.x, center.y + 0.06f, frontZ),
           vec3(0.07f, 0.07f, 0.04f), COL_HURDLE_ARROW);
  draw_box(fb, cam, basis, vec3(center.x - 0.11f, center.y - 0.04f, frontZ),
           vec3(0.07f, 0.07f, 0.04f), COL_HURDLE_ARROW);
  draw_box(fb, cam, basis, vec3(center.x + 0.11f, center.y - 0.04f, frontZ),
           vec3(0.07f, 0.07f, 0.04f), COL_HURDLE_ARROW);
  draw_box(fb, cam, basis, vec3(center.x, center.y - 0.12f, frontZ),
           vec3(0.2f, 0.04f, 0.03f), shade_color(COL_HURDLE_ARROW, 0.75f));
}

static void draw_entity(Framebuffer *fb, const CameraTransform *cam,
                        const CamBasis *basis, const GameEntity *e,
                        float time) {
  float laneX = (float)e->lane * GAME_CONFIG.laneWidth;
  Bounds b;
  Vec3 half;

  switch (e->kind) {
    case ENTITY_OBSTACLE:
      if (!get_entity_bounds(e, &b)) {
        return;
      }
      half = b.halfSize;
      if (e->variant == OBSTACLE_BARRIER) {
        draw_crossing_barrier(fb, cam, basis, b.center, half);
      } else if (e->variant == OBSTACLE_LOW_BARRIER) {
        draw_jump_hurdle(fb, cam, basis, b.center, half, time);
      } else if (e->variant == OBSTACLE_OVERHEAD) {
        draw_slide_bar(fb, cam, basis, laneX, b.center, half);
      } else {
        draw_wooden_crate(fb, cam, basis, b.center, half);
      }
      break;

    case ENTITY_TRAIN: {
      const float carLen = 7.2f;
      float x = laneX;
      float bodyH = GAME_CONFIG.trainBodyHeight * 0.64f;
      float bodyY = GAME_CONFIG.trainBodyHeight * 0.32f;
      float halfW = GAME_CONFIG.laneWidth * 0.9f * 0.5f;
      float halfH = bodyH * 0.5f;
      float halfCar = carLen * 0.48f;
      int cars = e->cars;
      int c;
      int liv = hash_u32(e->id) % 7;
      uint32_t body = TRAIN_BODY[liv];
      uint32_t accent = TRAIN_ACCENT[liv];
      uint32_t roof = TRAIN_ROOF[liv];
      if (cars < 1) {
        cars = (int)(e->length / carLen + 0.5f);
        if (cars < 1) {
          cars = 1;
        }
      }
      for (c = 0; c < cars; c++) {
        float rearZ = e->positionZ - (float)c * carLen;
        float centerZ = rearZ - carLen * 0.5f;
        draw_train_car(fb, cam, basis, x, centerZ, halfW, halfH, halfCar, bodyY,
                       body, accent, roof, c == 0);
      }
      break;
    }

    case ENTITY_COIN:
      if (e->collected || !get_entity_bounds(e, &b)) {
        return;
      }
      {
        float spinAngle = time * 7.0f + e->positionZ * 0.35f;
        float squash = 0.22f + 0.78f * absf(cosf(spinAngle));
        float bobY = sinf(time * 5.0f + e->positionZ) * 0.08f;
        Vec3 center = vec3(b.center.x, b.center.y + bobY, b.center.z);
        /* Round spinning coin: rim → body → bright core */
        draw_billboard_disc(fb, cam, basis, center, 0.38f, squash, COL_COIN_RIM,
                            SHADE_GAMEPLAY);
        draw_billboard_disc(fb, cam, basis, center, 0.32f, squash, COL_COIN,
                            SHADE_GAMEPLAY);
        draw_billboard_disc(fb, cam, basis, center, 0.14f, squash, COL_COIN_CORE,
                            SHADE_GAMEPLAY);
      }
      break;

    case ENTITY_POWER_UP:
      if (e->collected || !get_entity_bounds(e, &b)) {
        return;
      }
      {
        float bobY = sinf(time * 4.0f + (float)e->id) * 0.16f;
        Vec3 c = vec3(b.center.x, b.center.y + bobY, b.center.z);
        uint32_t col = powerup_color(e->powerUpType);
        if (e->powerUpType == POWERUP_BOOST) {
          draw_box(fb, cam, basis, c, vec3(0.32f, 0.08f, 0.55f), col);
        } else if (e->powerUpType == POWERUP_MAGNET) {
          draw_box(fb, cam, basis, c, vec3(0.35f, 0.12f, 0.35f), col);
          draw_box(fb, cam, basis, vec3(c.x, c.y, c.z),
                   vec3(0.45f, 0.06f, 0.45f), shade_color(col, 1.2f));
        } else {
          draw_box(fb, cam, basis, c, vec3(0.28f, 0.28f, 0.28f), col);
          draw_box(fb, cam, basis, c, vec3(0.14f, 0.42f, 0.14f),
                   shade_color(col, 1.15f));
        }
      }
      break;

    case ENTITY_DECORATION: {
      float x = (float)e->lane * (GAME_CONFIG.laneWidth * 2.45f);
      if (e->style == DECOR_LAMP) {
        draw_box_scene(fb, cam, basis, vec3(x, 1.55f, e->positionZ),
                 vec3(0.1f, 1.7f, 0.1f), COL_LAMP);
        draw_box_scene(fb, cam, basis, vec3(x, 3.25f, e->positionZ),
                 vec3(0.28f, 0.28f, 0.28f), COL_LAMP_GLOW);
        draw_box_scene(fb, cam, basis, vec3(x + 0.22f, 2.4f, e->positionZ),
                 vec3(0.18f, 0.28f, 0.12f), COL_OVERHEAD_LIGHT);
      } else if (e->style == DECOR_SIGN) {
        uint32_t panel =
            (hash_u32(e->id) % 2 == 0) ? COL_SIGN : COL_SIGN_ALT;
        draw_box_scene(fb, cam, basis, vec3(x, 1.55f, e->positionZ),
                 vec3(0.09f, 1.55f, 0.09f), COL_LAMP);
        draw_box_scene(fb, cam, basis, vec3(x, 3.1f, e->positionZ),
                 vec3(0.08f, 0.55f, 0.9f), COL_BILLBOARD_FRAME);
        draw_box_scene(fb, cam, basis, vec3(x + 0.05f, 3.1f, e->positionZ),
                 vec3(0.06f, 0.48f, 0.8f), panel);
      } else {
        draw_box_scene(fb, cam, basis, vec3(x, 2.0f, e->positionZ),
                 vec3(0.375f, 2.2f, 0.375f), COL_PILLAR);
        draw_box_scene(fb, cam, basis, vec3(x, 4.15f, e->positionZ),
                 vec3(0.42f, 0.12f, 0.42f), COL_WALL_CAP);
      }
      break;
    }
  }
}

static void draw_char(Framebuffer *fb, int x, int y, char c, uint32_t color,
                      int scale) {
  const unsigned char *glyph;
  int row, col, sx, sy;
  int idx = font_index(c);
  glyph = FONT_5X7[idx];
  for (row = 0; row < 7; row++) {
    unsigned char bits = glyph[row];
    for (col = 0; col < 5; col++) {
      if (bits & (1u << (4 - col))) {
        for (sy = 0; sy < scale; sy++) {
          for (sx = 0; sx < scale; sx++) {
            put_pixel_hud(fb, x + col * scale + sx, y + row * scale + sy,
                          color);
          }
        }
      }
    }
  }
}

static void draw_char_outlined(Framebuffer *fb, int x, int y, char c,
                               uint32_t color, int scale) {
  int ox, oy;
  for (oy = -1; oy <= 1; oy++) {
    for (ox = -1; ox <= 1; ox++) {
      if (ox == 0 && oy == 0) {
        continue;
      }
      draw_char(fb, x + ox * scale, y + oy * scale, c, COL_HUD_OUTLINE, scale);
    }
  }
  draw_char(fb, x, y, c, color, scale);
}

static void draw_text(Framebuffer *fb, int x, int y, const char *text,
                      uint32_t color, int scale) {
  int cx = x;
  while (*text) {
    if (*text == '\n') {
      cx = x;
      y += (7 + 1) * scale;
      text++;
      continue;
    }
    draw_char_outlined(fb, cx, y, *text, color, scale);
    cx += (5 + 1) * scale;
    text++;
  }
}

static void fill_rect_hud(Framebuffer *fb, int x0, int y0, int x1, int y1,
                          uint32_t color) {
  int x, y;
  if (x0 < 0) {
    x0 = 0;
  }
  if (y0 < 0) {
    y0 = 0;
  }
  if (x1 > fb->width) {
    x1 = fb->width;
  }
  if (y1 > fb->height) {
    y1 = fb->height;
  }
  for (y = y0; y < y1; y++) {
    for (x = x0; x < x1; x++) {
      uint32_t dst = fb->pixels[y * fb->width + x];
      int a = (int)((color >> 24) & 0xFFu);
      if (a >= 250) {
        put_pixel_hud(fb, x, y, color | 0xFF000000u);
      } else {
        float t = (float)a / 255.0f;
        put_pixel_hud(fb, x, y, lerp_color(dst | 0xFF000000u, color | 0xFF000000u, t));
      }
    }
  }
}

static void draw_hud(Framebuffer *fb, const GameState *state) {
  char line[96];
  int y;
  const char *status = NULL;
  float mult = get_multiplier(state->effects, state->effectCount, &state->cheats);
  int scoreScale = 3;
  int panelW = fb->width < 520 ? 150 : 210;
  int scoreLen;
  int scoreX;

  /* Top score — Subway Surfers style: big centered number */
  sprintf(line, "%d", (int)state->score);
  scoreLen = (int)strlen(line);
  scoreX = (fb->width - scoreLen * (5 + 1) * scoreScale) / 2;
  fill_rect_hud(fb, scoreX - 18, 8, scoreX + scoreLen * (5 + 1) * scoreScale + 18,
                42, COL_HUD_PANEL_SOFT);
  draw_text(fb, scoreX, 14, line, COL_HUD, scoreScale);

  /* Coins panel top-left */
  fill_rect_hud(fb, 8, 8, 8 + panelW, 78, COL_HUD_PANEL);
  fill_rect_hud(fb, 8, 8, 14, 78, COL_HUD_GOLD);
  sprintf(line, "COINS %d", state->coins);
  draw_text(fb, 22, 16, line, COL_HUD_GOLD, 2);
  sprintf(line, "BEST %d", (int)state->highScore);
  draw_text(fb, 22, 36, line, COL_HUD_DIM, 2);
  sprintf(line, "%dm", (int)state->distance);
  draw_text(fb, 22, 56, line, COL_HUD_DIM, 2);

  /* Board charges top-right */
  fill_rect_hud(fb, fb->width - 118, 8, fb->width - 8, 48, COL_HUD_PANEL);
  fill_rect_hud(fb, fb->width - 14, 8, fb->width - 8, 48, COL_BOARD);
  sprintf(line, "BOARD %d", state->boardCharges);
  draw_text(fb, fb->width - 106, 18, line, COL_BOARD, 2);

  if (mult > 1.01f) {
    sprintf(line, "x%d", (int)(mult + 0.1f));
    fill_rect_hud(fb, fb->width - 90, 56, fb->width - 8, 84, COL_HUD_PANEL);
    draw_text(fb, fb->width - 8 - (int)strlen(line) * 12, 62, line,
              COL_MULTIPLIER, 2);
  }

  if (state->effectCount > 0) {
    int i;
    int ex = 22;
    for (i = 0; i < state->effectCount; i++) {
      const char *label = "?";
      uint32_t col = COL_HUD;
      switch (state->effects[i].type) {
        case POWERUP_MAGNET:
          label = "MAG";
          col = COL_MAGNET;
          break;
        case POWERUP_MULTIPLIER:
          label = "x2";
          col = COL_MULTIPLIER;
          break;
        case POWERUP_INVINCIBLE:
          label = "SHIELD";
          col = COL_INVINCIBLE;
          break;
        case POWERUP_BOOST:
          label = "JET";
          col = COL_BOOST;
          break;
      }
      fill_rect_hud(fb, ex - 4, 88, ex + (int)strlen(label) * 6 + 4, 104,
                    COL_HUD_PANEL_SOFT);
      draw_text(fb, ex, 90, label, col, 1);
      ex += (int)strlen(label) * 6 + 14;
    }
  }

  switch (state->status.type) {
    case STATUS_READY:
      status = "METRO RUSH";
      break;
    case STATUS_PAUSED:
      status = "PAUSED";
      break;
    case STATUS_GAME_OVER:
      status = "GAME OVER";
      break;
    case STATUS_RUNNING:
      status = NULL;
      break;
  }

  if (status != NULL) {
    int len = (int)strlen(status);
    int titleScale = 3;
    int charW = (5 + 1) * titleScale;
    int tx = (fb->width - len * charW) / 2;
    int ty = fb->height / 2 - 70;
    fill_rect_hud(fb, tx - 28, ty - 20, tx + len * charW + 28, ty + 100,
                  COL_HUD_PANEL);
    fill_rect_hud(fb, tx - 28, ty - 20, tx - 20, ty + 100, COL_HUD_ACCENT);
    fill_rect_hud(fb, tx + len * charW + 20, ty - 20, tx + len * charW + 28,
                  ty + 100, COL_HUD_GOLD);
    draw_text(fb, tx, ty, status, COL_HUD, titleScale);
    if (state->status.type == STATUS_READY) {
      draw_text(fb, (fb->width - 14 * 12) / 2, ty + 42, "ENTER TO START",
                COL_HUD_GOLD, 2);
      draw_text(fb, 16, fb->height - 64, "A/D LANE   W JUMP   S SLIDE",
                COL_HUD_DIM, 1);
      draw_text(fb, 16, fb->height - 48, "P PAUSE   M MUTE   ` CHEATS",
                COL_HUD_DIM, 1);
      draw_text(fb, 16, fb->height - 32, "1-4 TOGGLE   5 BOARD  6/7 BONUS",
                COL_HUD_DIM, 1);
    } else if (state->status.type == STATUS_GAME_OVER) {
      sprintf(line, "SCORE %d", (int)state->score);
      draw_text(fb, (fb->width - (int)strlen(line) * 12) / 2, ty + 42, line,
                COL_HUD_GOLD, 2);
      draw_text(fb, (fb->width - 16 * 12) / 2, ty + 68, "ENTER TO RESTART",
                COL_HUD_DIM, 2);
    } else if (state->status.type == STATUS_PAUSED) {
      draw_text(fb, (fb->width - 11 * 12) / 2, ty + 42, "P TO RESUME",
                COL_HUD_DIM, 2);
    }
  }

  if (g_show_cheats) {
    int cheatScale = 2;
    int cheatLineH = (7 + 1) * cheatScale + 8;
    int cheatPanelH = cheatLineH * 7 + 10;
    int cheatPanelW = fb->width < 520 ? 190 : 230;

    fill_rect_hud(fb, 8, 108, 8 + cheatPanelW, 108 + cheatPanelH, COL_HUD_PANEL);
    fill_rect_hud(fb, 8, 108, 14, 108 + cheatPanelH, COL_HUD_ACCENT);

    y = 116;
    draw_text(fb, 22, y, "CHEATS", COL_HUD, cheatScale);
    y += cheatLineH;
    sprintf(line, "1 IMMORTAL %s", state->cheats.immortal ? "ON" : "OFF");
    draw_text(fb, 22, y, line,
              state->cheats.immortal ? COL_HUD_GOLD : COL_HUD, cheatScale);
    y += cheatLineH;
    sprintf(line, "2 SPEED %s", speed_mode_label(state->cheats.speedMode));
    draw_text(fb, 22, y, line,
              state->cheats.speedMode != SPEED_NORMAL ? COL_HUD_GOLD : COL_HUD,
              cheatScale);
    y += cheatLineH;
    sprintf(line, "3 FLY %s", state->cheats.fly ? "ON" : "OFF");
    draw_text(fb, 22, y, line,
              state->cheats.fly ? COL_HUD_GOLD : COL_HUD, cheatScale);
    y += cheatLineH;
    sprintf(line, "4 NO MAG %s", state->cheats.noMagnets ? "ON" : "OFF");
    draw_text(fb, 22, y, line,
              state->cheats.noMagnets ? COL_HUD_GOLD : COL_HUD, cheatScale);
    y += cheatLineH;
    sprintf(line, "5 NO JET %s", state->cheats.noBoost ? "ON" : "OFF");
    draw_text(fb, 22, y, line,
              state->cheats.noBoost ? COL_HUD_GOLD : COL_HUD, cheatScale);
    y += cheatLineH;
    sprintf(line, "6 LIGHT %s", lighting_mode_label(state->cheats.lightingMode));
    draw_text(fb, 22, y, line,
              state->cheats.lightingMode != LIGHT_DAY ? COL_HUD_GOLD
                                                           : COL_HUD,
              cheatScale);
  }

  if (state->muted) {
    draw_text(fb, fb->width - 70, 92, "MUTE", COL_HUD_DIM, 1);
  }
}

void render_init(void) {
  g_cam_ready = 0;
  g_zbuf = NULL;
  g_zbuf_w = 0;
  g_zbuf_h = 0;
  g_show_cheats = 0;
  apply_lighting_mode(LIGHT_DAY);
}

void render_toggle_cheat_overlay(void) {
  g_show_cheats = !g_show_cheats;
}

void render_frame(Framebuffer *fb, GameState *state, float dt) {
  GameEntity flat[MAX_FLATTEN_ENTITIES];
  int count;
  int i;
  CamBasis basis;

  if (fb == NULL || state == NULL || fb->pixels == NULL) {
    return;
  }

  ensure_zbuf(fb->width, fb->height);
  apply_lighting_mode(state->cheats.lightingMode);
  clear_framebuffer(fb);

  if (!g_cam_ready) {
    g_cam = create_initial_camera(state);
    g_cam_ready = 1;
  } else {
    g_cam = calculate_camera(state, &g_cam, dt > 0.0f ? dt : 0.016f);
  }

  basis = make_basis(&g_cam, fb->width, fb->height);
  draw_sky_props(fb, &g_cam, &basis, state);
  draw_ground(fb, &g_cam, &basis, state);

  count = flatten_entities(state, flat, MAX_FLATTEN_ENTITIES);
  for (i = 0; i < count; i++) {
    draw_entity(fb, &g_cam, &basis, &flat[i], state->elapsedSeconds);
  }

  draw_player(fb, &g_cam, &basis, state);
  draw_hud(fb, state);
}
