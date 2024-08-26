/*
** EPITECH PROJECT, 2024
** MINISHELL1
** File description:
** elementary functions
*/

#include "../include/my.h"

void free_tab(char **tab)
{
    int i = 0;

    if (tab == NULL)
        return;
    while (tab[i] != NULL) {
        free(tab[i]);
        i++;
    }
    free(tab);
}

char *remove_end(char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] == '\n')
            str[i] = '\0';
        i++;
    }
    return str;
}

int my_strlen(char *str)
{
    int i = 0;

    while (str[i] != '\0')
        i++;
    return i;
}

char *my_strcat(char *str, char *src)
{
    int i = 0;
    int j = 0;
    int n = my_strlen(str);
    int m = my_strlen(src);
    char *dest = malloc(sizeof(char) *(n + m + 1));

    while (str[i] != '\0') {
        dest[i] = str[i];
        i++;
    }
    while (src[j] != '\0') {
        dest[i] = src[j];
        j++;
        i++;
    }
    dest[i] = '\0';
    return dest;
}

int my_strcmp(char *str1, char *str2)
{
    int i = 0;
    int j = 0;
    int n = my_strlen(str1);
    int k = my_strlen(str2);

    while (i < n && j < k) {
        if (str1[i] == str2[j]) {
            i++;
            j++;
        }
        if (str1[i] > str2[j])
            return (str1[i] - str2[j]);
        if (str2[j] > str1[i])
            return (str2[j] - str1[i]);
    }
    return 0;
}
