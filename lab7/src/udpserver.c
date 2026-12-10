#include "get_opt.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    Options options;

    if (get_options(argc, argv, 0, &options) != 0) {
        exit(1);
    }

    int sockfd;
    ssize_t n;
    char *mesg = malloc(options.buffer_size + 1);
    char ipadr[16];

    if (mesg == NULL) {
        perror("malloc");
        exit(1);
    }

    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket problem");
        free(mesg);
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(options.port);

    if (bind(sockfd, (struct sockaddr *)&servaddr,
             sizeof(servaddr)) < 0) {
        perror("bind problem");
        close(sockfd);
        free(mesg);
        exit(1);
    }

    printf("SERVER starts...\n");

    while (1) {
        socklen_t len = sizeof(cliaddr);

        n = recvfrom(sockfd, mesg, options.buffer_size, 0,
                     (struct sockaddr *)&cliaddr, &len);

        if (n < 0) {
            perror("recvfrom");
            close(sockfd);
            free(mesg);
            exit(1);
        }

        mesg[n] = '\0';

        printf("REQUEST %s      FROM %s : %d\n",
               mesg,
               inet_ntop(AF_INET, &cliaddr.sin_addr, ipadr, sizeof(ipadr)),
               ntohs(cliaddr.sin_port));

        if (sendto(sockfd, mesg, n, 0,
                   (struct sockaddr *)&cliaddr, len) < 0) {
            perror("sendto");
            close(sockfd);
            free(mesg);
            exit(1);
        }
    }
}
