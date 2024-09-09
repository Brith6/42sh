/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

int count_lines(char **tab)
{
    int i = 0;

    for (i = 0; tab[i] != NULL; i++);
        return i;
}

int my_str_is_num(char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] != '-' && (str[i] > 57 || str[i] < 48))
            return 84;
        i++;
    }
    return 0;
}

int repeat_command(char **tab, char **env, char **path, char *str)
{
    int n = 0;
    int j = 0;

    if (count_lines(tab) < 3) {
        write(2, "repeat: Too few arguments.\n", 27);
        return 1;
    }
    if (my_str_is_num(tab[1]) == 84) {
        write(2, "repeat: Badly formed number.\n", 29);
        return 1;
    }
    n = atoi(tab[1]);
    if (n <= 0)
        return 0;
    *tab++;
    *tab++;
    for (int i = 0; i < n; i++)
        j = command_options(tab, env, path, str);
    repeat = 0;
    return j;
}
