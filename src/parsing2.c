/*
** EPITECH PROJECT, 2024
** cleanstr
** File description:
** c file
*/

#include "../include/my.h"

value_t len_loop(char *src, value_t d)
{
    while ((src[d.j] == ' ' || src[d.j] == '\t') && src[d.j] != '\0') {
        d.k++;
        d.j++;
    }
    return d;
}

int clean_len(char *src)
{
    value_t d = {0, 0, 0};
    int n = 0;
    int m = 0;

    while (src[d.j] != '\0') {
        if (src[d.j] == ' ' || src[d.j] == '\t') {
            d = len_loop(src, d);
            d.n++;
        }
        m = d.k + m;
        d.k = 0;
        d.j++;
    }
    n = d.j - m;
    n = n + d.n;
    return n;
}

int count(char *str)
{
    int i = 0;
    int j = 0;

    while (str[i] != '\0') {
        if (str[i] != '\t' && str[i] != ' ')
            j++;
        i++;
    }
    return j;
}

int clean_loop(char *src, int i)
{
    while ((src[i] == ' ' || src[i] == '\t') && src[i] != '\0')
        i++;
    return i;
}

static int cut_one(char *src, int i)
{
    if (src[i] == ' ' || src[i] == '\t')
        i = clean_loop(src, i);
    return i;
}

static val_t my_elseif(char *src, char *str, val_t p)
{
    if (src[p.i] != ' ' && src[p.i] != '\t') {
        str[p.j] = src[p.i];
        p.j++;
        p.i++;
    } else
        p.i++;
    return p;
}

char *clean(char *src)
{
    val_t p = {0, 0, 0};
    char *str = NULL;

    str = malloc(sizeof(char) * (clean_len(src) + 2));
    while (src[p.i] != '\0') {
        p.s = p.i;
        p.i = cut_one(src, p.i);
        if (p.i > p.s) {
            str[p.j] = ' ';
            p.j++;
        }
        p = my_elseif(src, str, p);
    }
    str[p.j] = '\0';
    return str;
}
