/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** c file
*/

#include "../include/my.h"

static int del_cut(list_t **list, char *str1)
{
    if (my_strcmp((*list)->key, str1) == 0) {
        *list = (*list)->next;
        return 1;
    }
}

static int cut_unset(list_t *cpy, list_t *prev, char *str1)
{
    if (my_strcmp(cpy->key, str1) == 0 &&
        cpy->next == NULL) {
        prev->next = NULL;
        free(cpy);
        cpy = NULL;
        return 1;
    }
    return 0;
}

list_t **del_back(list_t **list, char *str1, char *str2)
{
    int i = 0;
    list_t *cpy = *list;
    list_t *prev = *list;

    if (del_cut(list, str1) == 1)
        return NULL;
    while (cpy->next != NULL) {
        prev = cpy;
        cpy = cpy->next;
        if (cut_unset(cpy, prev, str1) == 1)
            return NULL;
        if (my_strcmp(str1, cpy->key) == 0) {
            prev->next = cpy->next;
            free(cpy);
            cpy = NULL;
            return NULL;
        }
    }
    return NULL;
}

char **my_unsetenv(char **env, char **tab, list_t **list)
{
    char *str1 = NULL;
    char *str2 = NULL;

    if (tab[2] == NULL) {
        str1 = my_strdup(tab[1]);
        str1 = my_strcat(str1, "=");
        del_back(list, str1, str2);
    } else {
        str1 = my_strdup(tab[1]);
        str1 = my_strcat(str1, "=");
        str2 = my_strdup(tab[2]);
        del_back(list, str1, str2);
    }
    return get_tab(list);
}

void free_list(list_t **list)
{
    int i = 0;
    list_t *cpy = *list;
    list_t *prev = *list;

    if (*list == NULL)
        return;
    while (cpy != NULL) {
        prev = cpy;
        cpy = cpy->next;
        if (prev->key != NULL)
            free(prev->key);
        if (prev->value != NULL)
            free(prev->value);
        free(prev);
    }
}
