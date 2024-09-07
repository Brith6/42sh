/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

char *my_strcpy(char *dest, char *src)
{
    int i = 0;

    if (src == NULL)
        return NULL;
    for (i = 0; src[i] != '\0'; i++)
        dest[i] = src[i];
    dest[i] = '\0';
    return dest;
}

static void my_swap(list_t **a, list_t **b)
{
    char *str = NULL;
    char *tab = NULL;

    str = malloc(sizeof(char) * (my_strlen((*a)->key) + 1));
    str = strcpy(str, (*a)->key);
    (*a)->key = my_strdup((*b)->key);
    (*b)->key = my_strdup(str);
    if ((*a)->value[0] == '\0' && (*b)->value[0] == '\0')
        return;
    if ((*a)->value != NULL && (*b)->value != NULL) {
        tab = malloc(sizeof(char) * (my_strlen((*a)->value) + 1));
        tab = strcpy(tab, (*a)->value);
        (*a)->value = my_strdup((*b)->value);
        (*b)->value = my_strdup(tab);
    }
}

static int run(list_t *cpy)
{
    int i = 0;

    while (cpy != NULL) {
        cpy = cpy->next;
        i++;
    }
    return i;
}

list_t **list_tab(int f)
{
    int k = 0;
    list_t *cpy = *local;
    list_t **tab = malloc(sizeof(list_t) * (f + 1));

    while (cpy != NULL) {
        tab[k] = cpy;
        cpy = cpy->next;
        k++;
    }
    tab[k] = NULL;
    return tab;
}

int place_pivot(list_t **tab, int d, int f)
{
    list_t *pivot = NULL;
    int a = d;
    int b = d;
    int n = 0;

    pivot = tab[f];
    while (a < f) {
        if (strcmp((tab[a])->key, pivot->key) <= 0) {
            my_swap(&tab[b], &tab[a]);
            b++;
            n++;
        }
        a++;
    }
    my_swap(&tab[b], &tab[f]);
    if (n != 0)
        return b;
    else
        return (b + 1);
}

int recursive_sort(list_t **tab, int a, int b)
{
    int i = 0;

    if (a < b) {
        i = place_pivot(tab, a, b);
        recursive_sort(tab, a, i - 1);
        recursive_sort(tab, i, b);
    }
    return 0;
}

int sort_local_variables(void)
{
    list_t *cpy = *local;
    list_t **tab = NULL;
    int i = run(cpy);

    if (i > 1) {
        tab = list_tab(i);
        recursive_sort(tab, 0, (i - 1));
    }
    return 0;
}
