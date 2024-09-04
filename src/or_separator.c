/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

int s_or;

int find_or(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '|' && str[i + 1] == '|')
            return 1;
    return 0;
}

int handle_separator_or(int echo, char **tab, char **path, char **env)
{
    char **tab1 = NULL;

    s_or = 0;
    for (int i = 0; tab[i] != NULL; i++) {
        if (find_or(tab[i]) == 1) {
            tab1 = my_str_to_word_array(tab[i], '|');
            s_or = 1;
            echo = split(echo, tab1, path, env);
        }
    }
    return echo;
}

int options_in_split(int echo, char *st, char **path, char **env)
{
    char **tab1 = NULL;
    char *str = NULL;

    k = find_pipe(st);
    if (k == 1) {
        tab1 = split_words(st);
        str = check_redirect(tab1);
        echo = my_getline(env, tab1, path, str);
    }
    echo = return_in_split(tab1, st, path, env);
    return echo;
}
