#include "get_opt.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    Options options;

    if (get_options(argc, argv, 1, &options) != 0) {
        exit(1);
    }

    int fd;
    ssize_t nread;
    char *buf = malloc(options.buffer_size);

    if (buf == NULL) {
        perror("malloc");
        exit(1);
    }

    struct sockaddr_in servaddr;

    if ((fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creating");
        free(buf);
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;

    if (inet_pton(AF_INET, options.address, &servaddr.sin_addr) != 1) {
        fprintf(stderr, "Bad address\n");
        close(fd);
        free(buf);
        exit(1);
    }

    servaddr.sin_port = htons(options.port);

    if (connect(fd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        close(fd);
        free(buf);
        exit(1);
    }

    write(1, "Input message to send\n", 22);

    while ((nread = read(0, buf, options.buffer_size)) > 0) {
        if (write(fd, buf, nread) < 0) {
            perror("write");
            close(fd);
            free(buf);
            exit(1);
        }
    }

    close(fd);
    free(buf);

    exit(0);
}
