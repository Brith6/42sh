/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** my.h
*/

#ifndef MY_H
    #define MY_H

    #include <stddef.h>
    #include <time.h>
    #include <errno.h>
    #include <stdarg.h>
    #include <stddef.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <string.h>
    #include <stdio.h>
    #include <ncurses.h>
    #include <sys/stat.h>
    #include <dirent.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <stddef.h>
    #include <stdio.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <signal.h>
    #include "struct.h"

char *returntime(void);
history_t *initialise_history(void);
int display_history(history_t *list);
int delete_history(history_t **list);
int append_to_history(history_t **list, char *data);
int condition_history(history_t **list, request_t **now);
int delete_request(history_t **list, int ref, char *data);
char *search_in_history(history_t **list, int id, char *data);
char *replace_to_history(history_t **list, int id, char *data);

#endif
