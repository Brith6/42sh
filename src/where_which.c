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

static int handle_where(char **tab, char *str)
{
    if ((my_strcmp(str, "setenv") == 0 ||
    my_strcmp(str, "unsetenv") == 0 || my_strcmp(str, "set") == 0) &&
    my_strcmp(tab[0], "which") == 0)
        printf("%s: shell built-in command.\n", str);
    if (my_strcmp(str, "cd") == 0 && my_strcmp(tab[0], "where") == 0)
            write(1, "cd is a shell built-in\n", 23);
    return 0;
}

int cut_where_which_command(char **tab, char *str)
{
    handle_where(tab, str);
    if (my_strcmp(str, "cd") == 0 && my_strcmp(tab[0], "which") == 0) {
            printf("cd: shell built-in command.\n");
            return 1;
    }
    if (my_strcmp(str, "echo") == 0 && my_strcmp(tab[0], "where") == 0)
            write(1, "echo is a shell built-in\n", 25);
    if (my_strcmp(str, "echo") == 0 && my_strcmp(tab[0], "which") == 0) {
            printf("echo: shell built-in command.\n");
            return 1;
    }
    if ((my_strcmp(str, "setenv") == 0 ||
    my_strcmp(str, "unsetenv") == 0 || my_strcmp(str, "set") == 0) &&
    my_strcmp(tab[0], "where") == 0) {
        printf("%s is a shell built-in\n", str);
        return 1;
    }
    return 0;
}

int where_which_command(char **tab, char **env, char **path)
{
    int is_command = 0;
    char *str = NULL;
    int l = 0;

    for (int i = 1; tab[i] != NULL; i++) {
        if (cut_where_which_command(tab, tab[i]) == 1)
            continue;
        str = my_strcat("/", tab[i]);
        is_command = where_is_command(tab, str, env, path);
        if (is_command == 1)
            l = 1;
        if (is_command == 1 && strcmp(tab[0], "which") == 0)
            printf("%s: Command not found.\n", tab[i]);
    }
    return l;
}
