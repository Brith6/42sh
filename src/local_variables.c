/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

static int extract_key_len(char *str)
{
    int i = 0;

    for (i = 0; str[i] != '\0' && str[i] != '='; i++);
    return i;
}

static char *extract_key(char *str)
{
    int i = 0;
    char *key = malloc(sizeof(char) * (extract_key_len(str) + 1));

    while (str[i] != '\0' && str[i] != '=') {
        key[i] = str[i];
        i++;
    }
    key[i] = '\0';
    return key;
}

static int extract_value_len(char *str)
{
    int i = 0;
    int j = 0;

    for (i = 0; str[i] != '\0' && str[i] != '='; i++);
    if (str[i] != '\0' && str[i] == '=') {
        i++;
        while (str[i] != '\0') {
        j++;
        i++;
        }
    }
    return j;
}

char *copy_in_extract_value(char *str, char *value, int i, int j)
{
    while (str[i] != '\0') {
        value[j] = str[i];
        i++;
        j++;
    }
    value[j] = '\0';
    return value;
}

static char *extract_value(char *str)
{
    int i = 0;
    int j = 0;
    int n = extract_value_len(str);
    char *value = NULL;

    if (n == 0)
        return "\0";
    value = malloc(sizeof(char) * (n + 1));
    while (str[i] != '\0') {
        if (str[i] == '=')
            break;
        i++;
    }
    i++;
    value = copy_in_extract_value(str, value, i, j);
    return value;
}

static int cut_push_local(list_t *cpy, list_t *new, char *str1)
{
    list_t *prev = cpy;

    while (cpy != NULL) {
        prev = cpy;
        if (strcmp(cpy->key, str1) == 0) {
            cpy->key = my_strdup(new->key);
            cpy->value = my_strdup(new->value);
            return 0;
        }
        cpy = cpy->next;
    }
    prev->next = new;
    return 0;
}

int push_local(list_t **local, char *str)
{
    list_t *new = malloc(sizeof(list_t));
    list_t *cpy = *local;
    char *key = extract_key(str);

    new->key = my_strdup(key);
    new->value = my_strdup(extract_value(str));
    new->next = NULL;
    if (*local == NULL) {
        *local = new;
    } else
        cut_push_local(cpy, new, key);
    return 0;
}

int disp_local(list_t **local)
{
    list_t *cpy = *local;

    while (cpy != NULL) {
        if (cpy->value != NULL)
            printf("%s %s\n", cpy->key, cpy->value);
        else
            printf("%s\n", cpy->key);
        cpy = cpy->next;
    }
    return 0;
}

int set_variable(char **tab, list_t **local)
{
    if (tab[1] == NULL)
        return disp_local(local);
    for (int i = 1; tab[i] != NULL; i++) {
        if (!(tab[i][0] >= 'A' && tab[i][0] <= 'Z') &&
        (!(tab[i][0] >= 'a' && tab[i][0] <= 'z'))) {
        write(2, "set: Variable name must begin with a letter.\n", 45);
        return 1;
    }
        push_local(local, tab[i]);
    }
    sort_local_variables();
    return 0;
}
