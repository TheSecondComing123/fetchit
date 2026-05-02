#include "core.h"
#include <sys/utsname.h>

module_result get_kernel() {
    static struct utsname u;

    if (uname(&u) != 0) {
        return (module_result){
            .label = "Kernel",
            .value = "unknown"
        };
    }

    return (module_result){
        .label = "Kernel",
        .value = u.release
    };
}
