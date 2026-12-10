CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: tcpclient tcpserver udpclient udpserver

tcpclient: src/tcpclient.c src/get_opt.h
	$(CC) $(CFLAGS) src/tcpclient.c -o tcpclient

tcpserver: src/tcpserver.c src/get_opt.h
	$(CC) $(CFLAGS) src/tcpserver.c -o tcpserver

udpclient: src/udpclient.c src/get_opt.h
	$(CC) $(CFLAGS) src/udpclient.c -o udpclient

udpserver: src/udpserver.c src/get_opt.h
	$(CC) $(CFLAGS) src/udpserver.c -o udpserver

clean:
	rm -f tcpclient tcpserver udpclient udpserver

.PHONY: all clean
