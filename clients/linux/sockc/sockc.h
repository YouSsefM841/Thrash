#ifndef SOCKC_H
#define SOCKC_H
int init_socket(); // initialize a socket  and return its file descriptor , -1 on failure
struct addrinfo* get_info(char * host , char* port); // get address info for the given host and port , return NULL on failure
int connect_socket(int socketfd , struct addrinfo* info); // connect the given socket to the given address info , return -1 on failure
int send_data(int socketfd , char* data, size_t len); // send data through the given socket , return -1 on failure
int receive_data(int socketfd , char* buffer , size_t len); // receive data from the given socket , return -1 on failure
#endif