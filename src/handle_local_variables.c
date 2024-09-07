/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

list_t **local;

char *search(char *str)
{
    list_t *cpy = *local;
    char *key = NULL;
    int n = 0;

    str++;
    key = strdup(str);
    while (cpy != NULL) {
        if (strcmp(key, cpy->key) == 0) {
            str = strdup(cpy->value);
            n++;
        }
        cpy = cpy->next;
    }
    if (n == 0) {
        fprintf(stderr, "%s: Undefined variable.\n", key);
        free(key);
        return NULL;
    }
    free(key);
    return str;
}

static int cut_change_tab(char **tab, int i)
{
    if (tab[i][0] == '$') {
        tab[i] = search(tab[i]);
        if (tab[i] == NULL)
            return 1;
    }
    return 0;
}

int change_tab(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++) {
        if (cut_change_tab(tab, i) == 1)
            return 1;
    }
    return 0;
}

int local_settings(char **tab)
{
    if (my_strcmp(tab[0], "echo") == 0)
        return echo_local(tab);
    if (my_strcmp(tab[0], "set") == 0)
        return set_variable(tab, local);
    if (my_strcmp(tab[0], "unset") == 0)
        return unset_variable(tab, local);
    return 0;
}

int local_variables_commands(char **tab)
{
    if (echo_local(tab) == 1)
        return 1;
    if (strcmp(tab[0], "echo") == 0)
        change_tab(tab);
    if (my_strcmp(tab[0], "set") == 0 || my_strcmp(tab[0], "unset") == 0)
        return local_settings(tab);
    return 2;
}

static int cut_echo_local(char **tab, int i)
{
    if (tab[i][0] == '$') {
        tab[i] = search(tab[i]);
        if (tab[i] == NULL)
            return 1;
    }
    return 0;
}

int echo_local(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++) {
        if (cut_echo_local(tab, i) == 1)
        return 1;
    }
    return 0;
}
