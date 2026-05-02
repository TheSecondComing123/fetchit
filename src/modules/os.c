#include "core.h"
#include <stdio.h>
#include <string.h>

module_result get_os() {
    static char buffer[128];
    FILE *f = fopen("/etc/os-release", "r");

    if (!f) {
        return (module_result){"OS", "unknown"};
    }

    while (fgets(buffer, sizeof(buffer), f)) {
        if (strncmp(buffer, "PRETTY_NAME=", 12) == 0) {
            fclose(f);

            char *start = strchr(buffer, '=') + 1;

            // remove quotes/newline crud
            start[strcspn(start, "\n")] = 0;

            return (module_result){"OS", start};
        }
    }

    fclose(f);
    return (module_result){"OS", "unknown"};
}
