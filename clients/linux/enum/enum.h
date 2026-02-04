#ifndef ENUM_H
#define ENUM_H

char * get_kbd_event_path(char * pattern); // look for the keyboard event file in /dev/input/by-path/  by matching the given pattern,
// resolve linking return the correct event file path in /dev/input/eventX - otherwise return NULL
char* ltrim(char* str); //trim leadings relative path symbols - by returning a pointer to the first non relative path symbol character (".","/")
#endif // ENUM_H