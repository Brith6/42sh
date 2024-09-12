/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

int f_or;
int f_and;

int find_or_in_tab(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++)
        if (find_or(tab[i]) == 1)
            return 1;
    return 0;
}

int and_loop(char **tab2, char **path, char **env)
{
    for (int k = 0; tab2[k] != NULL; k++) {
        echo = options_in_split(echo, tab2[k], path, env);
        if (echo != 0 && f_or == 1)
            break;
        if (echo != 0 && f_or != 1)
            return -1;
    }
    return echo;
}

int condition_in_or_loop(int result, char **tab2, char **path, char **env)
{
    if (len(tab2) > 1) {
        s_and = 1;
        result = and_loop(tab2, path, env);
        if (result == -1)
            return echo;
        s_and = 0;
    }
    return -1;
}

int or_loop(char **path, char **env, char *str)
{
    char **tab1 = NULL;
    char **tab2 = NULL;
    int result = 0;

    tab1 = my_str_to_word_array(str, '|');
    if (len(tab1) > 1)
        f_or = 1;
    for (int j = 0; tab1[j] != NULL; j++) {
        tab2 = my_str_to_word_array(tab1[j], '&');
        if (condition_in_or_loop(result, tab2, path, env) != -1)
            return echo;
        if (f_or == 0 || (f_or == 1 && find_and(tab1[j]) != 1 &&
        find_or(tab1[j]) != 1))
            echo = options_in_split(echo, tab1[j], path, env);
        if (f_or == 1 && echo == 0)
            return echo;
    }
    return -1;
}

int or_priority(char **tab, char **path, char **env)
{
    for (int i = 0; tab[i] != NULL; i++) {
        if (or_loop(path, env, tab[i]) != -1)
            return echo;
    }
    return echo;
}
