/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

int where_is_command(char **tab, char *str, char **env, char **path)
{
    int i = 1;
    int j = 0;
    char *command = NULL;

    while (path[i] != NULL) {
        command = my_strcat(path[i], str);
        if (access(command, F_OK) == 0) {
            write(1, command, my_strlen(command));
            write(1, "\n", 1);
            j++;
        }
        if (j == 1 && my_strcmp(tab[0], "which") == 0)
            return 0;
        i++;
    }
    free(command);
    if (j != 0)
        return 0;
    else
        return 1;
}

int where_which_command(char **tab, char **env, char **path)
{
    int is_command = 0;
    char *str = NULL;
    int l = 0;

    for (int i = 1; tab[i] != NULL; i++) {
        if (my_strcmp(tab[i], "cd") == 0) {
            write(1, "cd is a shell built-in\n", 23);
        }
        if (my_strcmp(tab[i], "setenv") == 0 ||
        my_strcmp(tab[i], "unsetenv") == 0) {
            write(1, tab[i], my_strlen(tab[i]));
            write(1, " is a shell built-in\n", 21);
            continue;
        }
        str = my_strcat("/", tab[i]);
        is_command = where_is_command(tab, str, env, path);
        if (is_command == 1)
            l = 1;
    }
    return l;
}
