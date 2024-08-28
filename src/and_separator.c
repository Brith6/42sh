/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

int s_and;

int find_and(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '&' && str[i + 1] == '&')
            return 1;
    return 0;
}

static int handle_separator_and(int echo, char **tab, char **path, char **env)
{
    char **tab1 = NULL;

    s_and = 0;
    for (int i = 0; tab[i] != NULL; i++) {
        if (find_and(tab[i]) == 1) {
            tab1 = my_str_to_word_array(tab[i], '&');
            s_and = 1;
            echo = split(echo, tab1, path, env);
        }
    }
    return echo;
}

int return_in_split(char **tab1, char *str, char **path, char **env)
{
    if (k == 1 && s_and == 1 && echo != 0)
        return echo;
    echo = check_pipe(tab1, str, path, env);
    if (s_or == 0 && s_and == 0 && echo == 2)
        return 2;
    if (s_or == 0 && s_and == 0 && echo == 1)
        return 1;
    return echo;
}

int separators_options(char **tab, char *st, char **path, char **env)
{
    int i = 0;

    // printf("first line in the separator\n");
    if (s_and == 0 && find_and(st) == 1) {
        handle_separator_and(echo, tab, path, env);
        i++;
    } else if (s_or == 0 && find_or(st) == 1) {
        handle_separator_or(echo, tab, path, env);
        i++;
    }
    if (i == 0) {
        // printf("nothing is print before echo\n");
        echo = options_in_split(echo, st, path, env);
        if (s_or == 1 && echo == 0)
            return echo;
        if (s_or == 0 && echo != 0)
            return echo;
    }
    return -1;
}

int split(int echo, char **tab, char **path, char **env)
{
    for (int i = 0; tab[i] != NULL; i++) {
        // printf("nothing is print before echo separator\n");
        if (separators_options(tab, tab[i], path, env) != -1)
            return echo;
    }
    return echo;
}

int split1(char **env, char **tab, char **path)
{
    char **tab1 = NULL;
    char *save = NULL;
    int status = 0;
    char *str = NULL;

    for (int i = 0; tab[i] != NULL; i++) {
        tab1 = split_words(tab[i]);
        str = check_redirect(tab1);
        if (i == 0)
            check = 1;
        if (i != 0 && tab[i + 1] == NULL)
            check = 3;
        if (i != 0 && tab[i + 1] != NULL)
            check = 2;
        echo = my_getline1(env, tab1, path, str);
    }
    wait_process();
    return echo;
}
