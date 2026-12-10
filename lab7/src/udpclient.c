#include "get_opt.h"

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char **argv) {
    Options options;

    if (get_options(argc, argv, 1, &options) != 0) {
        exit(1);
    }

    int sockfd;
    ssize_t n;
    char *sendline = malloc(options.buffer_size);
    char *recvline = malloc(options.buffer_size + 1);

    if (sendline == NULL || recvline == NULL) {
        perror("malloc");
        free(sendline);
        free(recvline);
        exit(1);
    }

    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(options.port);

    if (inet_pton(AF_INET, options.address, &servaddr.sin_addr) != 1) {
        fprintf(stderr, "Bad address\n");
        free(sendline);
        free(recvline);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket problem");
        free(sendline);
        free(recvline);
        exit(1);
    }

    write(1, "Enter string\n", 13);

    while ((n = read(0, sendline, options.buffer_size)) > 0) {
        if (sendto(sockfd, sendline, n, 0,
                   (struct sockaddr *)&servaddr,
                   sizeof(servaddr)) == -1) {
            perror("sendto problem");
            close(sockfd);
            free(sendline);
            free(recvline);
            exit(1);
        }

        ssize_t received = recvfrom(sockfd, recvline,
                                    options.buffer_size, 0, NULL, NULL);

        if (received == -1) {
            perror("recvfrom problem");
            close(sockfd);
            free(sendline);
            free(recvline);
            exit(1);
        }

        recvline[received] = '\0';

        printf("REPLY FROM SERVER= %s\n", recvline);
    }

    close(sockfd);
    free(sendline);
    free(recvline);

    return 0;
}
