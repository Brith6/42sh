/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

static int tab_loop1(char *str, int i, char c, char b)
{
    while (str[i] == c || str[i] == b)
        i++;
    return i;
}

static int line1(char *str, char c, char b)
{
    int i = 0;
    int j = 0;

    while (str[i] != '\0') {
        if (str[i] == c || str[i] == b) {
            j++;
            i = tab_loop1(str, i, c, b);
        }
        if ((str[i] != c && str[i] != b) && str[i] != '\0')
            i++;
    }
    return j;
}

static int space1(char *src, int j, char c, char b)
{
    while (src[j] == c || src[j] == b)
        j++;
    return j;
}

int *col1(char *str, char c, char b)
{
    int *tab;
    int i = 0;
    int j = 0;
    int k = 0;

    tab = malloc(sizeof(int) * (line1(str, c, b) + 1));
    while (str[i] != '\0') {
        while ((str[i] != c && str[i] != b) && str[i] != '\0') {
            j++;
            i++;
        }
        tab[k] = j + 1;
        k++;
        j = 0;
        while (str[i] == c || str[i] == b) {
            i++;
        }
    }
    return tab;
}

static void replace_tabulations_by_space1(char *src)
{
    for (int i = 0; src[i] != '\0'; i++) {
        if (src[i] == '\t')
            src[i] = ' ';
    }
}

char **my_str_to_word_array1(char *src, char c, char b)
{
    value_t d = {0, 0, 0};
    int *tab = col1(src, c, b);
    char **str = NULL;

    str = malloc(sizeof(char *) * (line1(src, c, b) + 2));
    while (src[d.j] != '\0') {
        str[d.k] = malloc(sizeof(char) * tab[d.k]);
        for (d.j = d.j; TWO(src, d, b, c) && src[d.j] != '\0'; d.j++) {
            str[d.k][d.n] = src[d.j];
            d.n++;
        }
        str[d.k][d.n] = '\0';
        d.j = space1(src, d.j, c, b);
        d.k++;
        d.n = 0;
    }
    free(tab);
    str[d.k] = NULL;
    return (str);
}
