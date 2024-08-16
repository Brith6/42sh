/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** c file
*/

#include "../include/my.h"

static int count;

int len(char **tab)
{
    int i = 0;

    while (tab[i] != NULL)
        i++;
    return i;
}

static int list_lenght(list_t **list)
{
    int i = 0;
    list_t *cpy = *list;

    while (cpy != NULL) {
        i++;
        cpy = cpy->next;
    }
    return i;
}

int first_push_back(list_t **list, char *str)
{
    list_t *new = malloc(sizeof(list_t));
    list_t *cpy = *list;
    char *save = NULL;

    new->key = my_strndup(str);
    save = new->key;
    new->key = my_strcat(new->key, "=");
    free(save);
    new->value = my_str_is_value(str);
    new->next = NULL;
    free(str);
    if (*list == NULL)
        *list = new;
    else {
        while (cpy->next != NULL)
            cpy = cpy->next;
        cpy->next = new;
    }
    return 0;
}

static list_t **cut_push(list_t *cpy, list_t *new, char *str1, int len)
{
    while (cpy->next != NULL) {
        if (my_strncmp(cpy->key, str1, len) == 0) {
            cpy->key = my_strdup(new->key);
            cpy->value = my_strdup(new->value);
            return NULL;
        }
        cpy = cpy->next;
    }
    if (my_strncmp(cpy->key, str1, len) == 0) {
        cpy->key = my_strdup(new->key);
        cpy->value = my_strdup(new->value);
        return NULL;
    }
    cpy->next = new;
}

list_t **push_back(list_t **list, char *str1, char *str2)
{
    list_t *new = malloc(sizeof(list_t));
    list_t *cpy = *list;
    int n = 0;
    int len = my_strlen(str1);

    new->key = my_strdup(str1);
    new->value = my_strdup(str2);
    new->next = NULL;
    if (*list == NULL)
        *list = new;
    else
        cut_push(cpy, new, str1, len);
    return NULL;
}

char **get_tab(list_t **list)
{
    int i = 0;
    char **tab = NULL;
    list_t *cpy = *list;
    list_t *cpy1 = *list;

    i = list_lenght(list);
    tab = malloc(sizeof(char *) * (i + 1));
    i = 0;
    while (cpy1 != NULL) {
        if (cpy1->value == NULL)
            tab[i] = my_strdup(cpy1->key);
        else
            tab[i] = my_strcat(cpy1->key, cpy1->value);
        i++;
        cpy1 = cpy1->next;
    }
    tab[i] = NULL;
    return tab;
}

char **my_setenv(char **env, char **tab, list_t **list)
{
    char *str1 = NULL;
    char *str2 = NULL;

    if (tab[2] == NULL) {
        str1 = my_strdup(tab[1]);
        str1 = my_strcat(str1, "=");
        push_back(list, str1, str2);
    } else {
        str1 = my_strdup(tab[1]);
        str1 = my_strcat(str1, "=");
        str2 = my_strdup(tab[2]);
        push_back(list, str1, str2);
    }
    return get_tab(list);
}
