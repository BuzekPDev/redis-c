#include "string.h"
#include "command-types.h"
#include "../cache.h"
#include <string.h>

OutgoingMessage err(string errmsg) {
    return (OutgoingMessage) {
        .category = RESP_SIMPLE,
        .type = RESP_SIMPLE_STRING,
        .data.blob = {
            .data = errmsg,
            .size = strlen(errmsg)
        }
    };
}
OutgoingMessage ok() {
    return (OutgoingMessage) {
        .category = RESP_SIMPLE,
        .type = RESP_SIMPLE_STRING,
        .data.blob = {
            .data = "OK",
            .size = 2
        }
    };
}

OutgoingMessage set(Argument *arguments) {
    Argument arg1 = arguments[0];
    string key = arg1.value.raw;

    Argument arg2 = arguments[1];
    string value = arg2.value.raw;

    CacheOperationStatus status = sc_set(key, value);

    if (status == ERR) {
        return err("UNABLE_TO_SET_VALUE");
    }

    return ok();
}

OutgoingMessage get(Argument *arguments) {
    Argument arg1 = arguments[0];
    string key = arg1.value.raw;

    CacheEntry *entry = sc_get(key);

    if (entry == NULL) {
        return err("NO_VALUE_SET_FOR_KEY");
    }

    return (OutgoingMessage) {
        .category = RESP_BULK,
        .type = RESP_BULK_STRING,
        .data.blob = {
            .data = entry->value,
            .size = strlen(entry->value)
        }
    };
}

void init_string_commands() {
    define_command("SET", STRING_CMD, 2, (Argument[2]){ value("key"), value("value") }, set);
    define_command("GET", STRING_CMD, 1, (Argument[1]) { value("key") }, get);
}