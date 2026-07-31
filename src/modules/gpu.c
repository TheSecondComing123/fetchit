#include "util.h"
#include <lua.h>
#include <stdio.h>
#include <string.h>

static char out[256];

#if !defined(__APPLE__)
static const char *try_vulkan() {
    FILE *p = popen("vulkaninfo --summary 2>/dev/null | grep deviceName", "r");
    if (!p) return NULL;

    if (!fgets(out, sizeof(out), p)) {
        pclose(p);
        return NULL;
    }
    pclose(p);

    char *eq = strchr(out, '=');
    if (!eq) return NULL;

    eq++;
    while (*eq == ' ' || *eq == '\t') eq++;

    eq[strcspn(eq, "\n")] = 0;
    return (*eq) ? eq : NULL;
}

static const char *try_glx() {
    FILE *p = popen("glxinfo 2>/dev/null | grep -i 'renderer string'", "r");
    if (!p) return NULL;

    if (!fgets(out, sizeof(out), p)) {
        pclose(p);
        return NULL;
    }
    pclose(p);

    char *c = strchr(out, ':');
    if (!c) return NULL;

    c++;
    while (*c == ' ') c++;

    c[strcspn(c, "\n")] = 0;
    return (*c) ? c : NULL;
}

static const char *try_lspci() {
    FILE *p = popen("lspci 2>/dev/null | grep -E 'VGA|3D'", "r");
    if (!p) return NULL;

    if (!fgets(out, sizeof(out), p)) {
        pclose(p);
        return NULL;
    }
    pclose(p);

    char *gpu = strchr(out, ':');
    if (!gpu) return NULL;

    gpu++;
    while (*gpu == ' ') gpu++;

    char *rev = strstr(gpu, " (rev");
    if (rev) *rev = '\0';

    gpu[strcspn(gpu, "\n")] = 0;
    return (*gpu) ? gpu : NULL;
}
#endif

#if defined(__APPLE__)
static const char *try_system_profiler() {
    FILE *p = popen("system_profiler SPDisplaysDataType 2>/dev/null | awk -F': ' '/Chipset Model/{print $2; exit}'", "r");
    if (!p) return NULL;

    if (!fgets(out, sizeof(out), p)) {
        pclose(p);
        return NULL;
    }
    pclose(p);

    out[strcspn(out, "\n")] = 0;
    return out[0] ? out : NULL;
}
#endif

void get_gpu(lua_State *L) {
    const char *gpu = NULL;

#if defined(__APPLE__)
    gpu = try_system_profiler();
#else
    gpu = try_vulkan();
    if (!gpu) gpu = try_glx();
    if (!gpu) gpu = try_lspci();
#endif

    if (!gpu) gpu = "unknown";

    set_table_string(L, "gpu", "name", gpu);
}
