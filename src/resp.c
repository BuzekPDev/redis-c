#include "resp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int match_type(char *line) {
    switch (line[0]) {
        case '+':       return RESP_SSTRING;
        case '$':       return RESP_BSTRING;
        case '*':       return RESP_ARRAY;
    }

    return RESP_PARSE_ERR;
};


int expect_crlf(ParseState *state) {
    return state->str[state->cursor] == '\r'
        && state->str[state->cursor + 1] == '\n';
}

// returns slice of a string
char *str_slice(const char *str, int start, int end) {
    int len = end - start;

    // invalid range
    if (len < 0) {
        return NULL;
    }

    // allocate buffer
    char *buff = malloc(len+1);

    // invalid buffer
    if (buff == NULL) {
        return NULL;
    }

    // set chars
    for (int i = start; i < end; i++) {
        buff[i - start] = str[i];
    }

    // set terminal
    buff[end - start] = '\0';

    // yippie
    return buff;
}

int take_bytes(int count, ParseState *state, char **buff) {
    *buff = str_slice(state->str, state->cursor, state->cursor + count);
    state->cursor += count;
    return RESP_PARSE_OK;
};

RespMessage createRespString(char *val, int length, RespDataType type) {
    return (RespMessage) {
        .as.string.length = length,
        .as.string.value = val,
        .type = type,
        .status = RESP_PARSE_OK
    };
}
RespMessage createRespArray(RespMessage *items, int count) {
    return (RespMessage) {
        .as.array.count = count,
        .as.array.items = items,
        .type = RESP_ARRAY,
        .status = RESP_PARSE_OK
    };
}
RespMessage createRespParseError(RespDataType type) {
    return (RespMessage) {
        .type = type,
        .status = RESP_PARSE_ERR
    };
}

/**
 * Writes the next line to the buffer
 * Returns RespParseStatus
 */
int take_line(ParseState *state, char **buff) {
    // ptr checkpoint
    const int start = state->cursor;

    // loop until end of string
    while (state->str[state->cursor] != '\0') {
        // commit slice on found crlf
        if (expect_crlf(state)) {
            *buff = str_slice(
                state->str,
                start,
                state->cursor
            );

            state->cursor += 2;

            return RESP_PARSE_OK;
        }

        state->cursor++;
    }

    // reset cursor to checkpoint
    state->cursor = start;
    return RESP_PARSE_ERR;
};


RespMessage decode_sstring(ParseState *state) {
    char *buff;
    take_line(state, &buff);

    RespMessage msg = createRespString(
        buff,
        strlen(buff),
        RESP_SSTRING
    );

    return msg;
};

RespMessage decode_bstring(ParseState *state) {
    char *digits;
    take_line(state, &digits);

    if (!digits) {
        return createRespParseError(RESP_BSTRING);
    }

    int len = atoi(digits);
    char *val;

    take_bytes(len, state, &val);

    if (!expect_crlf(state)) {
        return createRespParseError(RESP_BSTRING);
    }

    state->cursor += 2;

    RespMessage msg = createRespString(
        val,
        len,
        RESP_BSTRING
    );

    return msg;
};

RespMessage decode_array(ParseState *state) {
    char *digits;
    take_line(state, &digits);

    if (!digits) {
        return createRespParseError(RESP_ARRAY);
    }

    int count = atoi(digits);
    RespMessage *items = malloc(sizeof(RespMessage) * count);

    for (int i = 0; i < count; i++) {
        items[i] = resp_decode(state);
    }

    return createRespArray(
        items,
        count
    );
};

RespMessage resp_decode(ParseState *state) {

    while (1) {
        char *fbyte;
        take_bytes(1, state, &fbyte);

        switch (match_type(fbyte)) {
            case RESP_SSTRING:
                return decode_sstring(state);
            case RESP_BSTRING:
                return decode_bstring(state);
            case RESP_ARRAY:
                return decode_array(state);

            default:
                printf("Not implemented");
                exit(1);
        }
    }
};


char *encode_sstring(const RespMessage *msg) {
    const char *val = msg->as.string.value
        ? msg->as.string.value
        : "";

    int needed = snprintf(NULL, 0, "+%s\r\n", val);

    if (needed < 0) {
        return NULL;
    }

    char *buff = malloc((size_t) needed + 1);
    if (!buff) {
        return NULL;
    }

    snprintf(buff, (size_t)needed + 1, "+%s\r\n", val);

    return buff;
}

char *encode_bstring(const RespMessage *msg) {
    const char *val = msg->as.string.value
        ? msg->as.string.value
        : "";

    int needed = snprintf(NULL, 0, "$%d\r\n%s\r\n", msg->as.string.length, val);

    if (needed < 0) {
        return NULL;
    }

    char *buff = malloc((size_t) needed + 1);

    if (!buff) {
        return NULL;
    }

    snprintf(buff, (size_t)needed + 1, "$%d\r\n%s\r\n", msg->as.string.length, val);

    return buff;
}

char *encode_array(const RespMessage *msg) {
    char *items = NULL;

    for (int i = 0; i < msg->as.array.count; i++) {
        char *item = resp_encode(&msg->as.array.items[i]);

        if (items == NULL) {
            items = malloc(strlen(item));
        } else {
            items = realloc(items, strlen(items) + strlen(item));
        }

        strcat(items, item);
    }

    int needed = snprintf(NULL, 0, "*%d\r\n%s\r\n", msg->as.string.length, items);

    if (needed < 0) {
        return NULL;
    }

    char *buff = malloc((size_t) needed + 1);

    if (!buff) {
        return NULL;
    }

    snprintf(buff, (size_t) needed + 1, "*%d\r\n%s\r\n", msg->as.string.length, items);
    return buff;
}


char *resp_encode(const RespMessage *msg) {
    if (!msg) return NULL;
    switch (msg->type) {
        case RESP_SSTRING:  return encode_sstring(msg);
        case RESP_BSTRING:  return encode_bstring(msg);
        case RESP_ARRAY:    return encode_array(msg);
        default:            return NULL;
    }
}