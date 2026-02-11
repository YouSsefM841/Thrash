#include <stdio.h>
#include <dirent.h>
#include "enum.h"
#include <errno.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <linux/limits.h>

#define BASE_PATH "/dev/input/by-id/"
#define EVENT_PATH "/dev/input/"




char * ltrim(char * str) {
    for(char i = 0; str[i] != '\0'; i++) {
        //trim leadings relative path symbols - by creating a new string that doesn't contain them
        if(str[i] == '.' || str[i] == '/') {
            continue;
        } else {
            return &str[i];
        }
    }
    return str; // if the string is empty or only contains '.' and '/' return the original string

}
char * get_kbd_event_path(char * pattern) {
    DIR  *dirp;
    struct dirent *entry;
    char* full_path = malloc(sizeof(char) * PATH_MAX);
    dirp = opendir(BASE_PATH);
    if (dirp == NULL) {
        printf("Failed to open directory: %s , check permissions \n", BASE_PATH);
        return NULL;
    }
    //errno = 0;
    //printf("DT_LNK value: %d\n", DT_LNK);
    while((entry = readdir(dirp)) != NULL) {

        char* res = strcasestr(entry->d_name, pattern);

        if (res != NULL) { // Found a matching entry
            
            if(entry->d_type == DT_LNK) {

                char symlink_path[PATH_MAX];

                snprintf(symlink_path, sizeof(symlink_path), "%s%s", BASE_PATH, entry->d_name);
                closedir(dirp);

                char resolved_symlink_path[PATH_MAX];
                ssize_t len = readlink(symlink_path, resolved_symlink_path, sizeof(resolved_symlink_path) - 1);
                if (len != -1) {
                    resolved_symlink_path[len] = '\0'; // Null terminate the string
                    printf("Resolved path: %s\n", resolved_symlink_path); 

                    snprintf(full_path, sizeof(char)* PATH_MAX, "%s%s", EVENT_PATH, ltrim(resolved_symlink_path));
                    printf("Full event path: %s\n", full_path);
                    return full_path;  // Return  resolved path

                }
                
                printf("Failed to resolve symlink: %s\n", symlink_path);
                return NULL;
            }
            
            printf("Entry found but is not a symlink: %s\n", entry->d_name);
            snprintf(full_path, PATH_MAX, "%s%s", BASE_PATH, entry->d_name);
            closedir(dirp);
            return full_path; //  full path without resolving since its not a symlink 
        }
        //printf("Checked entry: %s - no match\n", entry->d_name);
    }
    closedir(dirp);
    return NULL; 
}

