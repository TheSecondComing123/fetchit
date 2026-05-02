#ifndef CORE_H
#define CORE_H

typedef struct {
  const char *label;
  const char *value;
} module_result;

typedef module_result (*module_fn)();

typedef struct {
  const char *name;
  module_fn fn;
} module_t;
#endif
