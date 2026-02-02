#ifndef SOCKC_H
#define SOCKC_H
int init_socket(const char *ip, int port); // create - bind And listen on a socket   - returns -1 on failure 
int monitor_socket(int serverfd); // monitor socket for incoming connections

#endif