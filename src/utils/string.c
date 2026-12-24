#include <stddef.h>
#include <stdlib.h>
#include "string.h"

string slice(string str, size_t start, size_t end) {
    string buff = malloc(end - start + 1);

    int len = strlen(str);

    for (int i = start; i < end; i++) {
        if (i < 0) continue;
        if (i > len - 1) break;

        buff[i - start] = str[i];
    }

    buff[end - start] = '\0';

    return buff;
}

string take(string str, size_t bytes) {
    string buff = malloc(bytes + 1);
    int len = strlen(str);

    for (int i = 0; i < bytes; i++) {
        if (i > len-1) break;

        buff[i] = str[i];
    }

    buff[bytes] = '\0';

    return buff;
}
