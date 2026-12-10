#ifndef GET_OPT_H
#define GET_OPT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#include <limits.h>

typedef struct {
    char *address;
    int port;
    size_t buffer_size;
} Options;

static int parse_number(const char *str, long max, long *result) {
    char *end;
    errno = 0;

    long value = strtol(str, &end, 10);

    if (errno != 0 || end == str || *end != '\0' ||
        value < 1 || value > max) {
        return -1;
    }

    *result = value;
    return 0;
}

static int get_options(int argc, char **argv, int is_client, Options *options) {
    static const struct option client_options[] = {
        {"address", required_argument, NULL, 'a'},
        {"port", required_argument, NULL, 'p'},
        {"buffer", required_argument, NULL, 'b'},
        {NULL, 0, NULL, 0}
    };

    static const struct option server_options[] = {
        {"port", required_argument, NULL, 'p'},
        {"buffer", required_argument, NULL, 'b'},
        {NULL, 0, NULL, 0}
    };

    int opt;
    int has_address = 0;
    int has_port = 0;
    int has_buffer = 0;
    long value;

    options->address = NULL;
    options->port = 0;
    options->buffer_size = 0;

    opterr = 0;

    while ((opt = getopt_long(
                argc,
                argv,
                is_client ? "a:p:b:" : "p:b:",
                is_client ? client_options : server_options,
                NULL)) != -1) {

        switch (opt) {
            case 'a':
                options->address = optarg;
                has_address = 1;
                break;

            case 'p':
                if (parse_number(optarg, 65535, &value) != 0) {
                    fprintf(stderr, "Invalid port\n");
                    return -1;
                }

                options->port = (int)value;
                has_port = 1;
                break;

            case 'b':
                if (parse_number(optarg, INT_MAX, &value) != 0) {
                    fprintf(stderr, "Invalid buffer size\n");
                    return -1;
                }

                options->buffer_size = (size_t)value;
                has_buffer = 1;
                break;

            default:
                fprintf(stderr, "Unknown or incomplete argument\n");
                return -1;
        }
    }

    if (optind != argc || !has_port || !has_buffer ||
        (is_client && !has_address)) {
        fprintf(stderr, "Usage: %s %s\n",
                argv[0],
                is_client ? "-a <IP> -p <PORT> -b <BUFFER>" :
                            "-p <PORT> -b <BUFFER>");
        return -1;
    }

    return 0;
}

#endif
