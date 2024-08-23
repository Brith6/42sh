/*
** EPITECH PROJECT, 2024
** my_radar
** File description:
** parsing
*/

#include "../include/my.h"

static int find_lenght(char *str)
{
    int i = 0;

    while (str[i] != '\0' && str[i] != '=')
        i++;
    return i;
}

static value_t lenght_loop(char *str, value_t d)
{
    while (str[d.j] != '\0') {
        d.j++;
        d.n++;
    }
    return d;
}

static int lenght(char *str)
{
    value_t d = {0, 0, 0};

    while (str[d.k] != '\0') {
        if (str[d.k] == '=') {
            d.j = d.k;
            d = lenght_loop(str, d);
            break;
        }
        d.k++;
    }
    return d.n;
}

static char *value_loop(char *src, char *cpy, int j)
{
    int k = 0;

    while (src[j] != '\0') {
        cpy[k] = src[j];
        j++;
        k++;
    }
    cpy[k] = '\0';
    return cpy;
}

char *my_str_is_value(char *src)
{
    int i = 0;
    int j = 0;
    int k = 0;
    char *cpy = NULL;

    if (src == NULL)
        return NULL;
    cpy = malloc(sizeof(char) * (lenght(src) + 1));
    while (src[i] != '\0') {
        if (src[i] == '=') {
            j = i + 1;
            cpy = value_loop(src, cpy, j);
            break;
        }
        i++;
    }
    return (cpy);
}

char *my_strndup(char *src)
{
    int i = 0;
    int n = find_lenght(src);
    char *cpy = NULL;

    if (src == NULL)
        return NULL;
    cpy = malloc(sizeof(char) * (n + 1));
    while (src[i] != '\0' && i < n) {
        cpy[i] = src[i];
        i++;
    }
    cpy[i] = '\0';
    return (cpy);
}

int my_strncmp(char *str1, char *str2, int m)
{
    int i = 0;
    int j = 0;
    int n = my_strlen(str1);
    int k = my_strlen(str2);

    while (i < n && j < k) {
        if (str1[i] == str2[j]) {
            i++;
            j++;
        } else
            return 1;
        if (i == m && j == m)
            return 0;
    }
    return 1;
}

char *my_strdup(char *src)
{
    int i = 0;
    char *cpy = NULL;

    if (src == NULL)
        return NULL;
    cpy = malloc(sizeof(char) * (my_strlen(src) + 1));
    while (src[i] != '\0') {
        cpy[i] = src[i];
        i++;
    }
    cpy[i] = '\0';
    return (cpy);
}

char **split_words(char *str)
{
    char **tab = NULL;
    char *dest = cleanspace(str);
    int i = 0;

    tab = my_str_to_word_array1(dest, ' ', '\t');
    while (tab[i] != NULL) {
        i++;
    }
    i = i - 1;
    for (int j = 0; j < my_strlen(tab[i]); j++) {
        if (tab[i][j] == '\n') {
            tab[i][j] = '\0';
            break;
        }
    }
    if (tab[i][0] == '\0')
        tab[i] = NULL;
    free(dest);
    return tab;
}
