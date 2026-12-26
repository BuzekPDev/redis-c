#ifndef STRING_H
#define STRING_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct string {
    char *value;
    size_t len;
} string;

string strslice(const string *str, size_t start, size_t end);
string strbytes(const string *str, size_t bytes);

void strtoslice(string *str, size_t start, size_t end);
string strtakebytes(string *str, size_t bytes);

string str(const char *val);

#endif
