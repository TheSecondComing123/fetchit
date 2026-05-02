#include "core.h"

module_result get_os();

module_t modules[] = {
    {"os", get_os}
};

int module_count = sizeof(modules) / sizeof(modules[0]);
