#include <stdio.h>
#include <string.h>
#include "util.h"
#include <lua.h>

static void read_file_trim(const char *path, char *out, size_t size) {
    FILE *f = fopen(path, "r");
    if (!f) {
        strncpy(out, "unknown", size);
        return;
    }

    if (!fgets(out, size, f)) {
        strncpy(out, "unknown", size);
        fclose(f);
        return;
    }

    fclose(f);

    out[strcspn(out, "\n")] = 0;
}

void get_vendor(lua_State *L) {
#if defined(__APPLE__)
    {
        set_table_string(L, "vendor", "name", "Apple");

        const char *model = "unknown";
        char line[128];

        FILE *p = popen("system_profiler SPHardwareDataType 2>/dev/null | awk -F': ' '/Model Name/{print $2; exit}'", "r");
        if (p && fgets(line, sizeof(line), p)) {
            line[strcspn(line, "\n")] = 0;
            if (line[0]) model = line;
        }
        if (p) pclose(p);

        set_table_string(L, "vendor", "model", model);
        return;
    }
#endif

    char vendor[128];
    char product[128];

    read_file_trim("/sys/devices/virtual/dmi/id/sys_vendor", vendor, sizeof(vendor));
    read_file_trim("/sys/devices/virtual/dmi/id/product_name", product, sizeof(product));

    set_table_string(L, "vendor", "name", vendor);
    set_table_string(L, "vendor", "model", product);
}
