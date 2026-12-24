// Host check for display layout and settings. SPDX-License-Identifier: GPL-2.0-or-later
#include "vita_settings.h"
#include <cstdio>
#include <cstdlib>
using namespace tsukihime;
static void check(bool ok, const char *what) { if (!ok) { std::printf("FAIL: %s\n", what); std::exit(1); } }
static bool is(ViewRect r, int x, int y, int w, int h) { return r.x == x && r.y == y && r.w == w && r.h == h; }
static Settings parse(const char *text)
{
    FILE *fp = std::tmpfile(); std::fputs(text, fp); std::rewind(fp);
    Settings s = readSettings(fp); std::fclose(fp); return s;
}
int main()
{
    check(is(displayRect(DISPLAY_FIT, 960, 544, 640, 480), 118, 0, 724, 544), "fit");
    check(is(displayRect(DISPLAY_ORIGINAL, 960, 544, 640, 480), 160, 32, 640, 480), "original");
    check(is(displayRect(DISPLAY_STRETCH, 960, 544, 640, 480), 0, 0, 960, 544), "stretch");
    check(is(displayRect(DISPLAY_ORIGINAL, 960, 544, 1280, 960), 118, 0, 724, 544), "oversized game");
    check(nextDisplayMode(0) == 1 && nextDisplayMode(1) == 2 && nextDisplayMode(2) == 0 && nextDisplayMode(99) == 0, "cycle");
    Settings s = parse("display_mode=2\ndialogue_size=3\n");
    check(s.display_mode == 2 && s.dialogue_size == 3, "read");
    s = parse("display_mode=7\ndialogue_size=-1\ngarbage\n");
    check(s.display_mode == DISPLAY_FIT && s.dialogue_size == 0, "invalid values");
    FILE *fp = std::tmpfile(); Settings w = {1, 2};
    check(writeSettings(fp, w), "write"); std::rewind(fp);
    s = readSettings(fp); std::fclose(fp);
    check(s.display_mode == 1 && s.dialogue_size == 2, "round trip");
    check(readSettings(NULL).display_mode == DISPLAY_FIT, "missing file");
    std::puts("Display layouts, mode cycle and settings file: OK");
}
