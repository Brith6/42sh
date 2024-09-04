/*
** EPITECH PROJECT, 2024
** clean_str.c
** File description:
** clean string
*/

#include "../include/my.h"

char *condition(char *src, int j)
{
    if (src[j - 1] == ' ') {
        src[j - 1] = '\0';
    } else {
        src[j] = '\0';
    }
    return src;
}

char *cleaner(char *str)
{
    int len = strlen(str);
    char *src = malloc(sizeof(char) * len + 1);
    int j = 0;
    int k = 0;

    for (int i = 0; i < len; i++) {
        if (str[i] != ' ' && str[i] != '\t') {
            src[j] = str[i];
            k = 1;
            j++;
        }
        if (k == 1 && (str[i] == ' ' || str[i] == '\t')) {
            src[j] = ' ';
            k = 0;
            j++;
        }
    }
    condition(src, j);
}
