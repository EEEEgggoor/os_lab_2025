#include "get_opt.h"

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    Options options;

    if (get_options(argc, argv, 0, &options) != 0) {
        exit(1);
    }

    int lfd, cfd;
    ssize_t nread;
    char *buf = malloc(options.buffer_size);

    if (buf == NULL) {
        perror("malloc");
        exit(1);
    }

    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;

    if ((lfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        free(buf);
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(options.port);

    if (bind(lfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        close(lfd);
        free(buf);
        exit(1);
    }

    if (listen(lfd, 5) < 0) {
        perror("listen");
        close(lfd);
        free(buf);
        exit(1);
    }

    while (1) {
        socklen_t clilen = sizeof(cliaddr);

        if ((cfd = accept(lfd, (struct sockaddr *)&cliaddr, &clilen)) < 0) {
            perror("accept");
            close(lfd);
            free(buf);
            exit(1);
        }

        printf("connection established\n");

        while ((nread = read(cfd, buf, options.buffer_size)) > 0) {
            write(1, buf, nread);
        }

        if (nread == -1) {
            perror("read");
            close(cfd);
            close(lfd);
            free(buf);
            exit(1);
        }

        close(cfd);
    }
}
