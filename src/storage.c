#include "platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef METRO_WIN32
#include <windows.h>
#endif

#define SAVE_VERSION 6

static SpeedMode migrate_speed_mode_v5(int old) {
  switch (old) {
    case 1:
      return SPEED_LOW;
    case 2:
      return SPEED_HIGH;
    default:
      return SPEED_NORMAL;
  }
}

static LightingMode migrate_lighting_mode_v5(int old) {
  switch (old) {
    case 1:
      return LIGHT_EVENING;
    case 2:
      return LIGHT_NIGHT;
    case 3:
      return LIGHT_MORNING;
    default:
      return LIGHT_DAY;
  }
}

static LightingMode migrate_lighting_mode_v4(int old) {
  switch (old) {
    case 1:
      return LIGHT_MORNING;
    case 2:
      return LIGHT_DAY;
    case 3:
      return LIGHT_NIGHT;
    default:
      return LIGHT_DAY;
  }
}

static void default_save(SaveData *out) {
  memset(out, 0, sizeof(*out));
  out->highScore = 0.0f;
  out->totalCoins = 0;
  out->muted = false;
  out->cheats = DEFAULT_CHEATS;
}

static void build_save_path(char *buf, size_t buflen) {
#ifdef METRO_LINUX
  const char *home = getenv("HOME");
  if (home != NULL && home[0] != '\0' && strlen(home) + 20 < buflen) {
    sprintf(buf, "%s/.metro-rush-save", home);
    return;
  }
  strncpy(buf, "metro-rush.save", buflen - 1);
  buf[buflen - 1] = '\0';
#elif defined(METRO_WIN32)
  char module[MAX_PATH];
  char *slash;
  DWORD n = GetModuleFileNameA(NULL, module, MAX_PATH);
  if (n > 0 && n < MAX_PATH) {
    slash = strrchr(module, '\\');
    if (slash == NULL) {
      slash = strrchr(module, '/');
    }
    if (slash != NULL) {
      *(slash + 1) = '\0';
      if (strlen(module) + 16 < buflen) {
        sprintf(buf, "%smetro-rush.save", module);
        return;
      }
    }
  }
  strncpy(buf, "metro-rush.save", buflen - 1);
  buf[buflen - 1] = '\0';
#else
  strncpy(buf, "metro-rush.save", buflen - 1);
  buf[buflen - 1] = '\0';
#endif
}

void storage_load(SaveData *out) {
  char path[512];
  FILE *f;
  int version = 0;
  int muted = 0;
  int immortal = 0;
  int maxSpeed = 0;
  int speedMode = 0;
  int lightingMode = 0;
  int fly = 0;
  int noMagnets = 0;
  int noBoost = 0;
  float highScore = 0.0f;
  int totalCoins = 0;

  if (out == NULL) {
    return;
  }
  default_save(out);
  build_save_path(path, sizeof(path));

  f = fopen(path, "r");
  if (f == NULL) {
    return;
  }

  if (fscanf(f, "version %d\n", &version) != 1) {
    fclose(f);
    return;
  }
  if (version != SAVE_VERSION && version != 3 && version != 4 && version != 5) {
    fclose(f);
    return;
  }
  if (fscanf(f, "highScore %f\n", &highScore) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "totalCoins %d\n", &totalCoins) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "muted %d\n", &muted) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "immortal %d\n", &immortal) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "maxSpeed %d\n", &maxSpeed) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "fly %d\n", &fly) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "noMagnets %d\n", &noMagnets) != 1) {
    fclose(f);
    return;
  }
  if (fscanf(f, "noBoost %d\n", &noBoost) != 1) {
    fclose(f);
    return;
  }
  if (version >= 4) {
    if (fscanf(f, "speedMode %d\n", &speedMode) != 1) {
      fclose(f);
      return;
    }
    if (fscanf(f, "lightingMode %d\n", &lightingMode) != 1) {
      fclose(f);
      return;
    }
  }
  fclose(f);

  out->highScore = highScore;
  out->totalCoins = totalCoins;
  out->muted = muted != 0;
  out->cheats.immortal = immortal != 0;
  out->cheats.fly = fly != 0;
  out->cheats.noMagnets = noMagnets != 0;
  out->cheats.noBoost = noBoost != 0;
  if (version >= 4) {
    if (speedMode >= 0 && speedMode <= (int)SPEED_LOW) {
      if (version >= SAVE_VERSION) {
        out->cheats.speedMode = (SpeedMode)speedMode;
      } else {
        out->cheats.speedMode = migrate_speed_mode_v5(speedMode);
      }
    }
    if (version >= SAVE_VERSION) {
      if (lightingMode >= 0 && lightingMode <= (int)LIGHT_MORNING) {
        out->cheats.lightingMode = (LightingMode)lightingMode;
      }
    } else if (version >= 5) {
      out->cheats.lightingMode = migrate_lighting_mode_v5(lightingMode);
    } else {
      out->cheats.lightingMode = migrate_lighting_mode_v4(lightingMode);
    }
  } else {
    out->cheats.speedMode = maxSpeed != 0 ? SPEED_HIGH : SPEED_NORMAL;
    out->cheats.lightingMode = LIGHT_DAY;
  }
}

void storage_save(const SaveData *data) {
  char path[512];
  FILE *f;
  if (data == NULL) {
    return;
  }
  build_save_path(path, sizeof(path));
  f = fopen(path, "w");
  if (f == NULL) {
    return;
  }
  fprintf(f, "version %d\n", SAVE_VERSION);
  fprintf(f, "highScore %.3f\n", data->highScore);
  fprintf(f, "totalCoins %d\n", data->totalCoins);
  fprintf(f, "muted %d\n", data->muted ? 1 : 0);
  fprintf(f, "immortal %d\n", data->cheats.immortal ? 1 : 0);
  fprintf(f, "maxSpeed %d\n",
          data->cheats.speedMode == SPEED_HIGH ||
                  data->cheats.speedMode == SPEED_SUPER_HIGH
              ? 1
              : 0);
  fprintf(f, "fly %d\n", data->cheats.fly ? 1 : 0);
  fprintf(f, "noMagnets %d\n", data->cheats.noMagnets ? 1 : 0);
  fprintf(f, "noBoost %d\n", data->cheats.noBoost ? 1 : 0);
  fprintf(f, "speedMode %d\n", (int)data->cheats.speedMode);
  fprintf(f, "lightingMode %d\n", (int)data->cheats.lightingMode);
  fclose(f);
}
