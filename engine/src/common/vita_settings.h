// Tsukihime Vita display layout and persistent port settings.
// SPDX-License-Identifier: GPL-2.0-or-later
#ifndef TSUKIHIME_VITA_SETTINGS_H
#define TSUKIHIME_VITA_SETTINGS_H

#include <cstdio>

namespace tsukihime {

enum DisplayMode {
    DISPLAY_FIT = 0,      // keep the aspect ratio, fill the screen height
    DISPLAY_ORIGINAL = 1, // one script pixel per screen pixel
    DISPLAY_STRETCH = 2,  // fill the whole screen, ignore the aspect ratio
    DISPLAY_MODE_COUNT = 3
};

struct ViewRect { int x, y, w, h; };

struct Settings {
    int display_mode;
    int dialogue_size;
};

inline Settings defaultSettings()
{
    Settings s = {DISPLAY_FIT, 0};
    return s;
}

inline int nextDisplayMode(int mode)
{
    return (mode < 0 || mode >= DISPLAY_MODE_COUNT - 1) ? 0 : mode + 1;
}

inline ViewRect displayRect(int mode, int device_w, int device_h, int game_w, int game_h)
{
    ViewRect r = {0, 0, device_w, device_h};
    if (mode == DISPLAY_STRETCH) return r;
    // A game larger than the screen cannot be shown 1:1, so fit it instead.
    if (mode == DISPLAY_ORIGINAL && game_w <= device_w && game_h <= device_h) {
        r.w = game_w;
        r.h = game_h;
    }
    else if (device_w * game_h > device_h * game_w)
        r.w = (device_h * game_w / game_h) & ~1;
    else
        r.h = (device_w * game_h / game_w) & ~1;
    r.x = (device_w - r.w) / 2;
    r.y = (device_h - r.h) / 2;
    return r;
}

// Unknown keys and out-of-range values are ignored, so a damaged file can
// never prevent the game from starting.
inline Settings readSettings(FILE *fp)
{
    Settings s = defaultSettings();
    if (!fp) return s;
    char line[128];
    int value;
    while (std::fgets(line, sizeof(line), fp)) {
        if (std::sscanf(line, "display_mode=%d", &value) == 1 &&
            value >= 0 && value < DISPLAY_MODE_COUNT) s.display_mode = value;
        else if (std::sscanf(line, "dialogue_size=%d", &value) == 1 &&
                 value >= 0 && value < 4) s.dialogue_size = value;
    }
    return s;
}

inline bool writeSettings(FILE *fp, const Settings &s)
{
    return fp && std::fprintf(fp, "display_mode=%d\ndialogue_size=%d\n",
                              s.display_mode, s.dialogue_size) > 0;
}

}
#endif
