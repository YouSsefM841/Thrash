#include <stdio.h>
#include "enum/enum.h"
#include "sockc/sockc.h"
#include <unistd.h>
#include <netdb.h>
#include <string.h>

#define JUDGE "unmagnetical-sheena-pursiest.ngrok-free.dev"
#define PORT "80"

int main(){
    

    char * data_s = 
    "GET / HTTP/1.1\r\n"
    "Host: unmagnetical-sheena-pursiest.ngrok-free.dev\r\n"
    "Connection: keep-alive\r\n"
    "\r\n";
    char  data_r[1024];
    int socketfd = init_socket();
    if (socketfd == -1){
        return -1 ;
    }
    struct addrinfo* info = get_info(JUDGE,PORT);
    if (info == NULL){
        return -1 ;
    }

    int status = connect_socket(socketfd,info);
    if (status == -1){
        return -1 ;
    }

    char* kbd_path = get_kbd_event_path("KeyBoard-event-kbd"); // this is the file to open and stream ! <<<<<<<<< this is the full path as a c string 

    status = send_data(socketfd,data_s,strlen(data_s));
    
    if (status ==-1){
        return -1 ;
    }

    status = receive_data(socketfd,data_r,sizeof(data_r));

    if (status == -1){
        return -1 ;
    }
    
    


    freeaddrinfo(info);
    close(socketfd);
    return 0;
}