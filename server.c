#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 6000
#define BACKLOG 4

int main(int argc, char *argv[]) {
    	int listener, clients[2];
    	struct sockaddr_in sa;
	//socklen_t sa_len = sizeof(sa);

	char buf0[BUFSIZ+1], buf1[BUFSIZ+1];
	fd_set fds;

	listener = socket(AF_INET, SOCK_STREAM, 0);
	if (listener < 0) { perror("socket"); exit(1); }
	printf("Socket created.\n");

	memset(&sa, 0, sizeof(sa));
	sa.sin_family = AF_INET;
    	sa.sin_port = htons(SERVER_PORT);
	sa.sin_addr.s_addr = inet_addr("127.0.0.1");

	if (bind(listener, (struct sockaddr*)&sa, sizeof(sa)) < 0) {
		perror("bind"); close(listener); exit(1);
	}
	printf("Socket bound.\n");
	if (listen(listener, BACKLOG) < 0) {
		perror("listen"); close(listener); exit(1);
	}

	printf("Listening...\n");

	clients[0] = accept(listener, NULL, NULL);
	if (clients[0] < 0) { perror("accept client 0"); exit(1); }

	clients[1] = accept(listener, NULL, NULL);
	if (clients[1] < 0) { perror("accept client 1"); exit(1); }

	for(;;) {

	        FD_ZERO(&fds);
 	        FD_SET(clients[0], &fds);
	        FD_SET(clients[1], &fds);

	        int maxfd = (clients[0] > clients[1]) ? clients[0] : clients[1];
	        printf("Selecting...");
	        select(maxfd + 1, &fds, NULL, NULL, NULL);

		if(FD_ISSET(clients[0], &fds)) {
		        int data = read(clients[0], buf0, sizeof buf0);
		        if(data > 0) { write(clients[1], buf0, data); }
		}

		if(FD_ISSET(clients[1], &fds)) {
			int data = read(clients[1], buf1, sizeof buf1);
		        if(data > 0) { write(clients[0], buf1, data); }
		}
	}

	return 0;
}

