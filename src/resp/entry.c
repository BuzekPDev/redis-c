#include "decoder.h"
#include "../utils/string.h"
// #include "encoder.h"
// #include "resp-types.h"
#include <stdio.h>
#include <stdlib.h>

// void print_msg_legacy(OutgoingMessage *msg, int depth) {
//     string spaces = malloc(depth);

//     for (int i = 0; i < (depth*7)+2; i++) {
//         spaces[i] = ' ';
//     }

//     spaces[depth*7+2] = '\0';

//     printf("{\n");
//     printf("  type: %d,\n", msg->type);
//     printf("  category: %d,\n", msg->category);
//     printf("  data: {\n");

//     switch (msg->type) {
//         case RESP_SIMPLE_STRING:
//         case RESP_SIMPLE_ERROR:
//         case RESP_BULK_STRING:
//         case RESP_NULL_BULK_STRING:
//             printf("    blob: {\n");
//             printf("      data: %s,\n", msg->data.blob.data);
//             printf("      size: %d\n", msg->data.blob.size);
//             printf("    }\n");

//             break;
//         case RESP_ARRAY:
//             printf("    array: {\n");
//             printf("      items: [\n");

//             for (int i = 0; i < msg->data.array.length; i++) {
//                 print_msg_legacy(&msg->data.array.items[i], depth+1);
//             }

//             printf("      ],\n");
//             printf("      length: %d\n", msg->data.array.length);
//             printf("    }\n");
//             break;
//         default:
//             break;
//     }

//     printf("  }\n");
//     printf("}\n");
// }


// void print_msg(IncomingMessage *msg) {
//     printf("{\n");
//     printf("  length: %d,\n", msg->length);
//     msg->error
//     ? printf("  error: \"%s\",\n", msg->error)
//     : printf("  error: NULL,\n");
//     printf("  items: [\n");

//     for (int i = 0; i < msg->length; i++) {
//     printf("    {\n");
//     printf("      value: %s,\n", msg->items[i].data);
//     printf("      lenght: %d\n", msg->items[i].size);
//     printf("    }%c\n", i == msg->length -1 ? ' ' : ',');
//     }

//     printf("  ]\n");
//     printf("}\n");
// }

void print_args(Arguments *args) {
    printf("{\n");
    printf("  len: %ld,\n", args->len);
    printf("  items: [\n");

    for (int i = 0; i < args->len; i++) {
    if (args->items[i].value == NULL) {
        continue;
    }
    printf("    {\n");
    printf("      value: %s,\n", args->items[i].value);
    printf("      len: %ld\n", args->items[i].len);
    printf("    }%c\n", i == args->len -1 ? ' ' : ',');
    }

    printf("  ]\n");
    printf("}\n");
}

// int main() {
//     const string simple_string = str("+PING\r\n");
//     // const string bulk_string = "$4\r\nPING\r\n";
//     // const string array = "*3\r\n$4\r\nPING\r\n+PONG\r\n*2\r\n*1\r\n+NESTED MESSAGE\r\n$18\r\nNESTED BULK STRING\r\n";
//     const string input_array = str("*3\r\n$4\r\nPING\r\n$4\r\nPONG\r\n$16\r\nLONG BULK STRING\r\n");
//     const string echo_command = str("*1\r\n$20\r\nsome argument string\r\n");

//     // input = resp_input(echo_command);
//     Arguments args = resp_decode(input_array);

//     print_args(&args);
//     // print_msg(&msg, 0);
//     // printf(""%s"", resp_encode(&msg));

//     return 0;
// }