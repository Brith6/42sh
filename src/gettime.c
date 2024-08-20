/*
** EPITECH PROJECT, 2024
** get time
** File description:
** get currrent time
*/

#include "../include/my.h"

char *returntime(void)
{
    time_t t;
    char *s = NULL;
    char *k = NULL;

    time(&t);
    s = ctime(&t);
    k = malloc(sizeof(char) * 6);
    strncpy(k, &s[11], 5);
    k[5] = '\0';
    return k;
}
