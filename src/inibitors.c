/*
** EPITECH PROJECT, 2024
** inibitors.c
** File description:
** inibitor functions
*/

#include "../include/my.h"

static int count_c(char *src, char sep)
{
    int i = 0;

    for (; src[i] != '\0'; i++);
    return i;
}

char *extract(char *c_str, char c1, char c2)
{
    char *src = malloc(sizeof(char) * strlen(c_str));
    int k = 0;
    int j = 0;

    for (k = 0; c_str[k] != c1; k++);
    for (int i = k + 1; c_str[i] != c2; i++) {
        src[j] = c_str[i];
        j++;
    }
    src[j] = '\0';
    return src;
}

char **mix_array(char *str1, char *str2, char *keep, char sep)
{
    int k = 0;
    char **array = malloc(sizeof(char *) *
    (count_c(str1, sep) + count_c(str2, sep) + 3));
    char **tab1 = my_str_to_word_array(cleaner(str1), sep);
    char **tab2 = my_str_to_word_array(cleaner(str2), sep);

    for (int i = 0; tab1[i] != NULL; i++) {
        array[k] = strdup(cleaner(tab1[i]));
        k++;
    }
    array[k] = strdup(keep);
    k++;
    for (int i = 0; tab2[i] != NULL; i++) {
        array[k] = strdup(cleaner(tab2[i]));
        k++;
    }
    array[k] = NULL;
    return array;
}

char **split_str1(char *src, char c1, char c2, char sep)
{
    int c = 0;
    int i = 0;
    char *str1 = NULL;
    char *str2 = NULL;
    char *keep = extract(src, c1, c2);
    char **array = NULL;

    for (c = 0; src[c] != c1; c++);
    str1 = malloc(sizeof(char) * (c + 1));
    strncpy(str1, src, c);
    str1[c] = '\0';
    for (i = c + 1; src[i] != c2; i++);
    str2 = strdup(&src[i + 1]);
    str2[strlen(src)] = '\0';
    array = mix_array(str1, str2, keep, sep);
    return array;
}

char **split_str(char *src, char sep)
{
    char **tab = NULL;

    if (count_c(src, '"') == 2)
        tab = split_str1(src, '"', '"', sep);
    if (count_c(src, '\'') == 2)
        tab = split_str1(src, '\'', '\'', sep);
    if (count_c(src, '"') == 0 && count_c(src, '\'') == 0)
        tab = my_str_to_word_array(src, sep);
    return tab;
}
