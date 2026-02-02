#include <stdio.h>
#include "sockc/sockc.h"
#define DST "127.0.0.1"
#define PORT 80

int main(){
    int serverfd = init_socket(DST, PORT);
    if(serverfd == -1){
        return -1;
    }
    int status = monitor_socket(serverfd);
    if(status == -1){
        return -1;
    }
    
    return 0;
}