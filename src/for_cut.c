/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** c file
*/

#include "../include/my.h"

int for_cut(char **tab, int echo)
{
    if (tab[0] == NULL || tab[0][0] == '\0')
        return 1;
    if (my_strcmp(tab[0], "echo") == 0 &&
        my_strcmp(tab[1], "$?") == 0) {
        disp_echo(echo);
        return 1;
    }
    return 0;
}

int find_slash(char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] == '/')
            return 1;
        i++;
    }
    return 0;
}
