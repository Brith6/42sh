/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** 42sh
*/

#include "../include/my.h"

int l_chaine(char const *str)
{
    int i = 0;

    for (i = 0; str[i] != '\0'; i++);
    return i;
}

int the_function(int i, char *str, char const *to_find)
{
    int k = 0;

    for (int j = 0; to_find[j] != '\0'; j++) {
        if (str[i + j] == to_find[j]) {
            k++;
        }
    }
    return k;
}

char *my_strstr(char *str, char *to_find)
{
    int l = l_chaine(to_find);
    int k = 0;
    int j = 0;
    int i = 0;

    if (to_find[0] == '\0')
        return NULL;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == to_find[0]) {
            k = the_function(i, str, to_find);
        }
        if (l == k) {
            return (str + i);
        }
        j = 0;
        k = 0;
    }
    return NULL;
}
