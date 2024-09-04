/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** c file
*/

#include "../include/my.h"

static int replace(char *src, char c, int i)
{
    for (i = i; src[i] != '\0' &&
    (!(src[i] >= 97 && src[i] <= 122)) && src[i] != ';' &&
    src[i] != '`' && src[i] != '"' && src[i] != '\''; i++)
        src[i] = ';';
    return i;
}

void replace_tab_space_by_semicolon(char *src, char c)
{
    for (int i = 0; src[i] != '\0'; i++) {
        if (src[i] == c)
            i = replace(src, c, i);
    }
}

static int tab_loop(char *str, int i, char c)
{
    while (str[i] == c)
        i++;
    return i;
}

static int line(char *str, char c)
{
    int i = 0;
    int j = 0;

    while (str[i] != '\0') {
        if (str[i] == c) {
            j++;
            i = tab_loop(str, i, c);
        }
        if (str[i] != c && str[i] != '\0')
            i++;
    }
    return j;
}

static int space(char *src, int j, char c)
{
    while (src[j] == c)
        j++;
    return j;
}

int *col(char *str, char c)
{
    int *tab;
    int i = 0;
    int j = 0;
    int k = 0;

    tab = malloc(sizeof(int) * (line(str, c) + 1));
    while (str[i] != '\0') {
        while (str[i] != c && str[i] != '\0') {
            j++;
            i++;
        }
        tab[k] = j + 1;
        k++;
        j = 0;
        while (str[i] == c) {
            i++;
        }
    }
    return tab;
}

char **my_str_to_word_array(char *src, char c)
{
    value_t d = {0, 0, 0};
    int *tab = col(src, c);
    char **str = NULL;

    str = malloc(sizeof(char *) * (line(src, c) + 2));
    while (src[d.j] != '\0') {
        str[d.k] = malloc(sizeof(char) * tab[d.k]);
        for (d.j = d.j; src[d.j] != c && src[d.j] != '\0'; d.j++) {
            str[d.k][d.n] = src[d.j];
            d.n++;
        }
        str[d.k][d.n] = '\0';
        d.j = space(src, d.j, c);
        d.k++;
        d.n = 0;
    }
    free(tab);
    str[d.k] = NULL;
    return (str);
}
