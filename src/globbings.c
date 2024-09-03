/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** globbings system
*/

#include "../include/my.h"
#include <dirent.h>
#include <stddef.h>
#include <string.h>

int check_if_globbing(char *cmd)
{
    char *str = NULL;

    for (int i = 0; cmd[i] != '\0'; i++){
        if (cmd[i] == '*' || cmd[i] == '[' || cmd[i] == ']' || cmd[i] == '?')
            return 1;
    }
}

int number_of_dot(char **the_path_composite, char *pwd)
{
    int nb_of_dot = 0;
    int nb_of_slash = 0;

    for (int i = 0; the_path_composite[i] != NULL; i++){
        if (strcmp(the_path_composite[i], "..") == 0)
            nb_of_dot++;
        else
            break;
    }
    for (int i = 0; pwd[i] != '\0'; i++){
        if (pwd[i] == '/')
            nb_of_slash++;
    }
    if (nb_of_slash < nb_of_dot)
        return -1;
    return nb_of_dot;
}

int total_number(char *pwd)
{
    int nb_of_slash = 0;

    for (int i = 0; pwd[i] != '\0'; i++){
        if (pwd[i] == '/')
            nb_of_slash++;
    }
    return nb_of_slash;
}

glob_t globbings(char **tab, int off)
{
    glob_t globbuf;
    int ver = 0;
    int p = 0;

    globbuf.gl_offs = 0;
    for (int j = 0; tab[j] != NULL; j++){
        p = 0;
        if (ver == 0 && check_if_globbing(tab[j])){
            glob(tab[j], GLOB_DOOFFS, NULL, &globbuf);
            ver = 1;
            p = 1;
        }
        if (p == 0 && check_if_globbing(tab[j]) && ver == 1){
            glob(tab[j], GLOB_DOOFFS | GLOB_APPEND, NULL, &globbuf);
        }
    }
    return globbuf;
}
