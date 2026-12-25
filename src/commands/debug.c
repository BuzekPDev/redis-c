#include "debug.h"
#include "command-types.h"
#include <stdio.h>

static const char *command_type_str(CommandType type) {
    switch (type) {
        case SYNTAX_ERR:     return "SYNTAX_ERR";
        case STRING_CMD:     return "STRING_CMD";
        case CONNECTION_CMD: return "CONNECTION_CMD";
        default:             return "UNKNOWN";
    }
}

static const char *arg_type_str(ArgumentType type) {
    switch (type) {
        case RARG_BYTES:      return "RARG_BYTES";
        case RARG_SUBCOMMAND: return "RARG_SUBCOMMAND";
        case RARG_ONEOF:      return "RARG_ONEOF";
        default:              return "UNKNOWN";
    }
}

static void print_indent(int depth) {
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
}

static void print_string_fields(const char *s, int depth) {
    print_indent(depth);
    if (s) {
        printf("value: \"%s\",\n", s);
        print_indent(depth);
        printf("length: %zu\n", strlen(s));
    } else {
        printf("value: NULL,\n");
        print_indent(depth);
        printf("length: 0\n");
    }
}

static void print_argument(const Argument *arg, int depth) {
    print_indent(depth);
    printf("{\n");

    print_indent(depth + 1);
    printf("type: %s,\n", arg_type_str(arg->type));

    if (arg->type == RARG_ONEOF) {
        print_indent(depth + 1);
        printf("options: [\n");
        for (int i = 0; i < arg->value.one_of.count; i++) {
            print_argument(&arg->value.one_of.options[i], depth + 2);
            printf("%c\n", i == arg->value.one_of.count - 1 ? ' ' : ',');
        }
        print_indent(depth + 1);
        printf("]\n");
    } else {
        print_string_fields(arg->value.raw, depth + 1);
    }

    print_indent(depth);
    printf("}");
}

void print_cmd(const Command *cmd) {
    printf("{\n");

    if (cmd->def) {
        printf("  def: {\n");
        printf("    type: %s,\n", command_type_str(cmd->def->type));
        cmd->def->name
            ? printf("    name: \"%s\",\n", cmd->def->name)
            : printf("    name: NULL,\n");
        printf("    arity: %d,\n", cmd->def->arity);
        printf("    arguments: [\n");

        int def_arg_count = cmd->def->arity < 0 ? -cmd->def->arity : cmd->def->arity;
        for (int i = 0; i < def_arg_count && cmd->def->arguments; i++) {
            print_argument(&cmd->def->arguments[i], 3);
            printf("%c\n", i == def_arg_count - 1 ? ' ' : ',');
        }

        printf("    ]\n");
        printf("  },\n");
    } else {
        printf("  def: NULL,\n");
    }

    printf("  arg_count: %d,\n", cmd->arg_count);
    printf("  args: [\n");

    for (int i = 0; i < cmd->arg_count; i++) {
        printf("    {\n");
        print_string_fields(cmd->args[i].value.raw, 3);
        printf("    }%c\n", i == cmd->arg_count - 1 ? ' ' : ',');
    }

    printf("  ]\n");
    printf("}\n");
}