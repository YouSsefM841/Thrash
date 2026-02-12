#include <stdio.h>
#include "sockc.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <poll.h>
#include <string.h>
#include <unistd.h>
#define BACKLOG 100








int init_socket(const char *ip, int port) {
    struct sockaddr_in server_addr;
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
    int reuse = 1;
    setsockopt(serverfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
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
    struct sockaddr_in client_addr;
    struct pollfd fds[BACKLOG];
    int addrlen = sizeof(client_addr);
    fds[0].events = POLLIN; // monitor for input events (if there's anything to read)
    fds[0].fd = serverfd; // set the server socket file descriptor
    nfds_t nfds = 1; // number of file descriptors to monitor
    while(1){
        sleep(2);
        int poll_count = poll(fds, nfds, -1); // wait indefinitely for an event
        if (poll_count == -1) {
            printf("Poll failed ! \n");
            return -1;
        }        
        for (int i = 0; i < nfds; i++){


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
                    
                    printf("fd : %d Has data to read \nAttempting to read it\n",fds[i].fd);
                    char recive_buffer[1024];
                    // the client is made to report 1 key press wait for a response to send the next the response can be whatever valid http request
                    char* allow_c= 
                    "HTTP/1.1 200 OK\r\n"
                    "Content-length: 0\r\n"
                    "Code: C\r\n"
                    "\r\n";
                    // recive
                    int recived_byte_count = recv(fds[i].fd,recive_buffer,sizeof(recive_buffer)-1,0);
                    printf("recived %d Bytes ! \n", recived_byte_count);
                    if( recived_byte_count > 0 ){ 
                        //add null terminator 
                        recive_buffer[recived_byte_count] ='\0';

                        printf("Read!\nData:%s\n",recive_buffer);
                        int sent_bytes = send(fds[i].fd,allow_c,strlen(allow_c),0);
                        if(sent_bytes != -1){
                            if(sent_bytes < strlen(allow_c)){
                                printf("partial send ! \n");
                            }
                            printf("Response Sent ! \n");

                        }else{
                            printf("Response failed !\n");
                        }    

                    }else if(recived_byte_count == 0){
                        printf("client closed connection ! \n (tcp level event)\n");
                        close(fds[i].fd);
                        fds[i]= fds[nfds-1];
                        nfds--;
                        i--;
                        
                    }    
                    else{
                        
                        printf("Error Reciving ! \n");
                        close(fds[i].fd);
                        fds[i]= fds[nfds-1];
                        nfds--;
                        i--;                        
                    }

                }
            }
            if (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) {
                printf("fd %d error/hangup, closing\n", fds[i].fd);
                close(fds[i].fd);
                fds[i] = fds[nfds - 1];   // swap with last
                nfds--;
                i--;
                continue;
            }            
    }
}
    return 0;
    
}
