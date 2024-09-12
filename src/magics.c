/*
** EPITECH PROJECT, 2024
** magics.c
** File description:
** handleling backticks
*/

#include "../include/my.h"

char **t;

static int find_pos(char *src)
{
    int j = 0;

    for (; src[j] != '\0'; j++) {
        if (src[j] == '`')
            break;
    }
    return j;
}

char *process_magic(char *src, int *c, int *i, int *k)
{
    int j = *i;
    int l = *c;
    int pos = find_char(*i, t);
    char *result = NULL;

    if (count_c(&src[pos], '`') == 1)
        (*i)++;
    else {
        result = extract(&src[pos], '`', '`');
        while (t[*i + 1] != NULL &&
            t[*i + 1][find_pos(t[*i + 1])] != '`')
            (*i)++;
        if (t[*i + 1] != NULL)
            (*i)++;
    }
    return result;
}

char **my_magic_array(char *src, char c, char b)
{
    int k = 0;
    int i = 0;
    int j = 0;
    char **array = NULL;

    t = split_str(src, c, b);
    array = malloc(sizeof(char *) * (count_words(t) + 1));
    for (; t[i] != NULL; i++) {
        j = find_pos(t[i]);
        if (t[i][j] == '`') {
            array[k] = process_magic(src, &j, &i, &k);
            k++;
        }
    }
    array[k] = NULL;
    return array;
}
