#include "util.h"
#include <string.h>

void strip_quotes(char *s) {
    if (!s) return;

    size_t len = strlen(s);

    if (s[0] == '"') {
        memmove(s, s + 1, len);
        len--;
    }

    if (len > 0 && s[len - 1] == '"') {
        s[len - 1] = 0;
    }
}
