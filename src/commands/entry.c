#include "../utils/string.h"
#include "init.h"
#include <string.h>
#include <stdio.h>
#include <stdio.h>
#include "debug.h"

// int main() {

//     const string echo = "*2\r\n$4\r\nECHO\r\n$20\r\nsome argument string\r\n";
//     const string ping = "*1\r\n$4\r\nPING\r\n";

//     Input input = resp_input(ping);
//     IncomingMessage msg = decode_incoming(&input);

//     init_commands();

//     Command cmd = command(&msg);

//     print_cmd(&cmd);

//     OutgoingMessage outgoing = cmd.def->handler(cmd.args);
//     string encoded = resp_encode(&outgoing);

//     printf("Encoded response: %s\n", encoded);
//     return 0;
// }