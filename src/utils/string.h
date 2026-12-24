#ifndef STRING_H
#define STRING_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef char *string;

string slice(string str, size_t start, size_t end);
string take(string str, size_t bytes);

#endif
