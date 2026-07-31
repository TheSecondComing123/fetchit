#include "util.h"
#include <lua.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#if defined(__APPLE__)
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <stdint.h>
#endif

static long parse_kb(const char *line) {
    return atol(line);
}

static double kb_to_gb(long kb) {
    return kb / 1024.0 / 1024.0;
}

#if defined(__APPLE__)
static double bytes_to_gb(uint64_t bytes) {
    return bytes / 1024.0 / 1024.0 / 1024.0;
}
#endif

void get_memory(lua_State *L) {
    static char line[256];

#if defined(__APPLE__)
    {
        uint64_t total = 0;
        size_t size = sizeof(total);
        sysctlbyname("hw.memsize", &total, &size, NULL, 0);

        mach_port_t host = mach_host_self();

        vm_size_t page_size = 0;
        host_page_size(host, &page_size);

        vm_statistics64_data_t stats = {0};
        mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
        host_statistics64(host, HOST_VM_INFO64, (host_info64_t)&stats, &count);

        uint64_t used = (uint64_t)(stats.active_count + stats.wire_count + stats.compressor_page_count) * page_size;
        if (used > total) used = total;

        uint64_t available = total - used;

        double total_gb = bytes_to_gb(total);
        double used_gb  = bytes_to_gb(used);
        double avail_gb = bytes_to_gb(available);
        double percent  = total ? (used * 100.0) / total : 0;

        set_table_number(L, "memory", "total_gb", total_gb);
        set_table_number(L, "memory", "used_gb", used_gb);
        set_table_number(L, "memory", "available_gb", avail_gb);
        set_table_number(L, "memory", "percent", percent);
        return;
    }
#endif

    FILE *f = fopen("/proc/meminfo", "r");
    if (!f) {
        set_table_string(L, "memory", "status", "unknown");
        set_table_number(L, "memory", "total_gb", 0);
        set_table_number(L, "memory", "used_gb", 0);
        set_table_number(L, "memory", "available_gb", 0);
        set_table_number(L, "memory", "percent", 0);
        return;
    }

    long total = 0;
    long available = 0;

    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "MemTotal:", 9) == 0)
            total = parse_kb(line + 9);

        if (strncmp(line, "MemAvailable:", 13) == 0)
            available = parse_kb(line + 13);
    }

    fclose(f);

    if (total == 0) {
        set_table_string(L, "memory", "status", "unknown");
        set_table_number(L, "memory", "total_gb", 0);
        set_table_number(L, "memory", "used_gb", 0);
        set_table_number(L, "memory", "available_gb", 0);
        set_table_number(L, "memory", "percent", 0);
        return;
    }

    long used = total - available;

    double total_gb = kb_to_gb(total);
    double used_gb  = kb_to_gb(used);
    double avail_gb = kb_to_gb(available);
    double percent  = (used * 100.0) / total;

    set_table_number(L, "memory", "total_gb", total_gb);
    set_table_number(L, "memory", "used_gb", used_gb);
    set_table_number(L, "memory", "available_gb", avail_gb);
    set_table_number(L, "memory", "percent", percent);
}
