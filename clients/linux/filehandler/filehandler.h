#ifndef FILEHANDLER_H
#define FILEHANDLER_H
int open_file_ro(char* path); // open file in read only mode, return file descriptor or -1 on error
int listen_for_kp(int fd); // listen for keypress events on opened keyboard event file descriptor - returns 1  if a keypress is detected, 0 otherwise
int read_and_filter_kp(int fd); // when listen_for_kb returns 1 this filters for key presses and returns the event code as int -  returns -1 on error
#endif 