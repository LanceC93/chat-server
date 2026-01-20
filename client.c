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

int main(int argc, char *argv[]) {
	int sock;
	char buffer1[BUFSIZ+1], buffer2[BUFSIZ+1];
	struct sockaddr_in sa;

	// //argument checks
	// if(argc != 3) {
	// 	printf("Usage: %s <sender> <receiver>", argv[0]);
	// 	return 1;
	// }

	//open output socket
	if((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
		perror("sock");
		return 2;
	}
	printf("Socket opened.\n");

	memset(&sa, '\0', sizeof(sa));
	sa.sin_family = AF_INET;
	sa.sin_port = htons(SERVER_PORT);
	sa.sin_addr.s_addr = inet_addr("127.0.0.1");

	printf("Connecting...\n");
	if(connect(sock, (struct sockaddr*)&sa, sizeof sa) < 0) {
		perror("connect");
		close(sock);
		return 3;
	}

	printf("Socket Connected.\n\n");

	fd_set fds;
	for (;;) {
    		FD_ZERO(&fds);
    		FD_SET(STDIN_FILENO, &fds);
    		FD_SET(sock, &fds);          
    		int maxfd = (sock > STDIN_FILENO) ? sock : STDIN_FILENO;

    		if (select(maxfd + 1, &fds, NULL, NULL, NULL) < 0) {
        		perror("select");
        		break;
    		}

    		if (FD_ISSET(STDIN_FILENO, &fds)) {
        		if (fgets(buffer1, sizeof(buffer1), stdin) == NULL) {
            			printf("Exiting.\n");
            			break;
        		}
        		write(sock, buffer1, strlen(buffer1)); 
		}

		if (FD_ISSET(sock, &fds)) {
        		int n = read(sock, buffer2, sizeof(buffer2) - 1);
        		if (n <= 0) {
            			printf("Server closed connection.\n");
        			break;
        		}
       			buffer2[n] = '\0';  
        		printf("%s", buffer2); 
    		}
	}
	close(sock);
	return 0;
}

