#include <stdlib.h>
#include <stdio.h>
#include "util.h"
#include <lua.h>

void get_wm(lua_State *L) {
#if defined(__APPLE__)
    {
        const char *candidates[] = {"yabai", "chunkwm", "Amethyst", "AeroSpace", "Rectangle", "Spectacle", "Magnet", "Hammerspoon"};
        char cmd[64];

        for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
            snprintf(cmd, sizeof(cmd), "pgrep -x %s > /dev/null", candidates[i]);
            if (system(cmd) == 0) {
                set_table_string(L, "wm", "name", candidates[i]);
                return;
            }
        }

        set_table_string(L, "wm", "name", "Aqua");
        return;
    }
#endif

    const char *wm = getenv("XDG_CURRENT_DESKTOP");
    if (!wm) wm = getenv("DESKTOP_SESSION");
    if (!wm) wm = "unknown";

    set_table_string(L, "wm", "name", wm);
}
