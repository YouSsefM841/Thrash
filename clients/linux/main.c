#include <stdio.h>
#include "enum/enum.h"
#include "sockc/sockc.h"
#include "filehandler/filehandler.h"
#include <unistd.h>
#include <netdb.h>
#include <string.h>
#include <stdlib.h>



#define JUDGE "unmagnetical-sheena-pursiest.ngrok-free.dev" 
#define PORT "80"


int main(){
    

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

    char* kbd_path = get_kbd_event_path("KeyBoard-event-kbd"); // this is  the file to open and stream ! <<<<<<<<< this is the full path as a c string 

    // open file and stream data to server here

        // placeholder 

    int fd = open_file_ro(kbd_path);

    if (fd == -1) {
        return -1;
    }

    free(kbd_path); 
    char  http_to_be_sent[1024];
    while(1){
        sleep(2);
        int kp = listen_for_kp(fd);

        if (kp == 1){ // general input event occured 

            int event_to_be_sent = read_and_filter_kp(fd);
            printf("main.c confirming it did ! ev_code : %d\n" , event_to_be_sent);

            // construct http request
            snprintf(http_to_be_sent, sizeof(http_to_be_sent), 
            "GET / HTTP/1.1\r\n"
            "Host: %s\r\n"
            "Connection: keep-alive\r\n"
            "Content-length: 0\r\n"
            "Code: %d\r\n"
            "\r\n", 
            JUDGE,event_to_be_sent);
            
            
            status = send_data(socketfd,http_to_be_sent,strlen(http_to_be_sent));
            if (status ==-1){
                return -1 ;
            }
            char data_r[1024];
            status = receive_data(socketfd,data_r,sizeof(data_r)-1);

            if (status == -1){
                return -1 ;
            }
            
            printf("Exchange complete ! \n");        
        }

    }
    




    
    


    freeaddrinfo(info);
    close(socketfd);
    return 0;
}