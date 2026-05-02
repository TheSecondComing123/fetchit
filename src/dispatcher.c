#include <string.h>
#include "dispatcher.h"
#include "core.h"

extern module_t modules [];
extern int module_count;

module_result run_module(const char *name) {
  for (int i = 0; i < module_count; i++) {
    if (strcmp(modules[i].name, name) == 0) {
      return modules[i].fn();
    }
  }

  return (module_result){
    .label = "??",
    .value = "module not found"
  };
}
