#include <stdio.h>
#include "sockc.h"
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>
struct addrinfo hints, *res ,*i;




int init_socket(){
    int socketfd = socket(AF_INET, SOCK_STREAM,0);
    if(socketfd == -1){
        printf("Socket Creation Failed ! \n");
        return -1 ; 
    }
    printf("Socket Created ! \n");

    return socketfd;
}

struct addrinfo* get_info(char * host , char* port){
    hints.ai_flags = 0;
    hints.ai_protocol = 0;
    hints.ai_canonname = NULL;
    hints.ai_addr = NULL;
    hints.ai_next = NULL;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(host,port,&hints,&res);
    if(status != 0){
        printf("Getaddrinfo Error : %s \n",gai_strerror(status));
        return NULL;
    }
    printf("info retrieved ! \n");
    return res;
}

int connect_socket(int socketfd , struct addrinfo* info){


    for(i = info ; i != NULL ; i = i->ai_next){
        if(connect(socketfd,i->ai_addr,i->ai_addrlen) == -1){
            continue;
        }else{
            printf("Connected ! \n");
            return 0 ;
        }
    }
    printf("Connection Failed ! \n %s \n",errno);
    return -1 ;
}

int send_data(int socketfd , char* data , size_t len){
    ssize_t bytes_sent = send(socketfd,data,len,0);
    if(bytes_sent == -1){
        printf("Send Error ! \n");
        return -1 ;
    }
    printf("Sent %d bytes ! \n",bytes_sent);
    return 0 ;
}

int receive_data(int socketfd , char* buffer , size_t len){
    ssize_t bytes_recived = recv(socketfd,buffer,len-1,0);
    if(bytes_recived == -1){
        printf("Recive Error ! \n");
        return -1 ;
    }
    buffer[bytes_recived] = '\0';
    printf("Recived %d bytes ! \n msg : %s\n",bytes_recived,buffer);
    return 0 ;
}