/*
** EPITECH PROJECT, 2024
** str_to_word_array
** File description:
** c file
*/

/*
** EPITECH PROJECT, 2024
** my_radar
** File description:
** parsing
*/

#include "../include/my.h"

int first_line(char *str)
{
    int i = 0;
    int j = 0;

    while (str[i] != '\0') {
        if (str[i] == '\n' || str[i] == ':' || str[i] == '=' ||
            str[i] == ' ') {
            j++;
        }
        i++;
    }
    return j;
}

int *nbr_col(char *str)
{
    int *tab;
    int i = 0;
    int j = 0;
    int k = 0;

    tab = malloc(sizeof(int) * (first_line(str) + 1));
    while (str[i] != '\0') {
        while (str[i] != ':' && str[i] != '\n' &&
            str[i] != '=' && str[i] != '\0') {
            j++;
            i++;
        }
        tab[k] = j + 1;
        k++;
        j = 0;
        while (str[i] == ':' || str[i] == '\n' || str[i] == '=') {
            i++;
        }
    }
    return tab;
}

int for_space(char *src, int j)
{
    while (src[j] == ':' || src[j] == '=' || src[j] == '\n')
        j++;
    return j;
}

char **my_str_to_line_array(char *src)
{
    value_t d = {0, 0, 0};
    int *tab = nbr_col(src);
    char **str = NULL;

    str = malloc(sizeof(char *) * (first_line(src) + 2));
    while (src[d.j] != '\0') {
        str[d.k] = malloc(sizeof(char) * tab[d.k]);
        while (src[d.j] != '\n' && src[d.j] != ':' && COND(src, d)) {
            str[d.k][d.n] = src[d.j];
            d.j++;
            d.n++;
        }
        str[d.k][d.n] = '\0';
        d.j = for_space(src, d.j);
        d.k++;
        d.n = 0;
    }
    str[d.k] = NULL;
    free(tab);
    return (str);
}
