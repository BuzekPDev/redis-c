#include "server.h"
#include <stdio.h>
#include "debug.h"

void print_client(const Client *c) {
    if (c == NULL) {
        printf("Client: (null)\n");
        return;
    }

    printf("Client %p\n", (const void *)c);

    if (c->connection != NULL) {
        printf("  connection: %p fd=%d\n", (void *)c->connection, c->connection->fd);
    } else {
        printf("  connection: (null)\n");
    }

    printf("  registered_at: %lld\n", (long long)c->registered_at);
    printf("  removed_at: %lld\n", (long long)c->removed_at);

    if (c->argv == NULL) {
        printf("  argv: (null)\n");
    } else {
        printf("  argv: len=%zu\n", c->argv->len);

        if (c->argv->items != NULL && c->argv->len <= 64) {
            for (size_t i = 0; i < c->argv->len; i++) {
                string s = c->argv->items[i];
                if (s.value != NULL && s.len <= 512) {
                    printf("    [%zu]: \"%.*s\" len=%zu\n", i, (int)s.len, s.value, s.len);
                } else {
                    printf("    [%zu]: value=%p len=%zu\n", i, (void *)s.value, s.len);
                }
            }
        }
    }

    if (c->cmd == NULL) {
        printf("  cmd: (null)\n");
    } else {
        string s = c->cmd->name;
        if (s.value != NULL && s.len <= 512) {
            printf("  cmd.name: \"%.*s\" len=%zu\n", (int)s.len, s.value, s.len);
        } else {
            printf("  cmd.name: value=%p len=%zu\n", (void *)s.value, s.len);
        }
        printf("  cmd.args: %p\n", (void *)c->cmd->args);
        printf("  cmd.handle: %s\n", c->cmd->handle != NULL ? "set" : "(null)");
    }

    if (c->reqbuff == NULL) {
        printf("  reqbuff: (null)\n");
    } else {
        string s = *c->reqbuff;
        if (s.value != NULL && s.len <= 512) {
            printf("  reqbuff: \"%.*s\" len=%zu\n", (int)s.len, s.value, s.len);
        } else {
            printf("  reqbuff: value=%p len=%zu\n", (void *)s.value, s.len);
        }
    }

    if (c->resbuff == NULL) {
        printf("  resbuff: (null)\n");
    } else {
        string s = *c->resbuff;
        if (s.value != NULL && s.len <= 512) {
            printf("  resbuff: \"%.*s\" len=%zu\n", (int)s.len, s.value, s.len);
        } else {
            printf("  resbuff: value=%p len=%zu\n", (void *)s.value, s.len);
        }
    }

    fflush(stdout);
}