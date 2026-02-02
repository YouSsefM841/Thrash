#include <stdio.h>
#include "sockc.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <poll.h>
#define BACKLOG 100

struct sockaddr_in server_addr;
struct pollfd fds[BACKLOG];
struct sockaddr_in client_addr;





int init_socket(const char *ip, int port) {
    // create socket address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    // create socket
    int serverfd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverfd ==-1){
        printf("Socket creation failed ! \n");
        return -1;
    }
    printf("Socket created successfully ! \n");

    // bind the socket 

    if(bind(serverfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1){
        printf("Socket bind failed ! \n");
        return -1;
    }
    printf("Socket Bound  ! \n");


    // listen on the socket
    if(listen(serverfd, BACKLOG) == -1){
        printf("Listening on socket failed ! \n");
        return -1;
    }
    printf("Socket Ready to accept connections ! \n");

    return serverfd;
}

int monitor_socket(int serverfd){
    int addrlen = sizeof(client_addr);
    fds[0].events = POLLIN; // monitor for input events (if there's anything to read)
    fds[0].fd = serverfd; // set the server socket file descriptor
    nfds_t nfds = 1; // number of file descriptors to monitor
    while(1){

        for (int i = 0; i < nfds; i++){
            int poll_count = poll(fds, nfds, -1); // wait indefinitely for an event
            if (poll_count == -1) {
                printf("Poll failed ! \n");
                return -1;
            }

            if (fds[i].revents & POLLIN) {
                if(fds[i].fd == serverfd){
                    // new connection request
                    int clientfd = accept(serverfd, (struct sockaddr*)&client_addr, &addrlen);
                    if (clientfd == -1) {
                        printf("Accepting connection failed ! \n");
                        return -1;  
                    }
                    fds[nfds].fd = clientfd;
                    fds[nfds].events = POLLIN;
                    nfds++;
                    printf("connection accepted !\n connected pilgrim : %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                }else{
                    // data from an existing connection
                    continue;
                }
            }
    }
}
    return 0;
    
}
