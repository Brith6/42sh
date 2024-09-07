/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

static int del_cut(list_t **local, char *str1)
{
    if (strcmp((*local)->key, str1) == 0) {
        *local = (*local)->next;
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

int del_local(list_t **local, char *key)
{
    int i = 0;
    list_t *cpy = *local;
    list_t *prev = *local;

    if (del_cut(local, key) == 1)
        return 0;
    while (cpy->next != NULL) {
        prev = cpy;
        cpy = cpy->next;
        if (cut_unset(cpy, prev, key) == 1)
            return 0;
        if (strcmp(key, cpy->key) == 0) {
            prev->next = cpy->next;
            free(cpy);
            cpy = NULL;
            return 0;
        }
    }
    return 0;
}

int unset_variable(char **tab, list_t **local)
{
    if (len(tab) < 2) {
        write(2, "unset: Too few arguments.\n", 26);
        return 1;
    }
    for (int i = 1; tab[i] != NULL; i++) {
        del_local(local, tab[i]);
    }
    return 0;
}
