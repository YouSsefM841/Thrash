#include "filehandler.h"
#include <fcntl.h>
#include <stdio.h>
#include <poll.h>
#include <linux/input.h>
#include <unistd.h>





int open_file_ro( char* path) {
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file ! \n");
        return -1;
    }
    printf("File opened ! \n");
    return fd;
}

int listen_for_kp(int fd){
    struct pollfd pfd;
    pfd.fd = fd;
    pfd.events = POLLIN;
    int result = poll(&pfd, 1, -1);
    if (result > 0 && (pfd.revents & POLLIN)) {
        
        return 1;
    }
    return 0;
}

int read_and_filter_kp(int fd){
    struct input_event ev;
    while(read(fd,&ev,sizeof(ev)) == sizeof(ev)){
        if(ev.type == EV_KEY && ev.value == 1){ // key  with value 1 (is pressed)
            printf("\nevent detected\n");
            return ev.code;
        }
        
    }
    return -1;
}