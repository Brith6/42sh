/*
** EPITECH PROJECT, 2024
** inibitors.c
** File description:
** inibitor functions
*/

#include "../include/my.h"

char **tab;

int count_words(char **tab)
{
    int i = 0;

    for (; tab[i] != NULL; i++);
    return i;
}

static int count_c(char *src, char c)
{
    int k = 0;

    for (int i = 0; src[i] != '\0'; i++) {
        if (src[i] == c)
            k++;
    }
    return k;
}

int find_char(int i, char **tab)
{
    int pos = 0;
    int k = 0;

    for (int j = 0; j < i; j++)
        pos += strlen(tab[j]) + 1;
    for (k = 0; tab[i][k] != '\0'; k++) {
        if (tab[i][k] == '\'' || tab[i][k] == '`' || tab[i][k] == '"')
            break;
    }
    return pos + k;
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

static int find_pos(char *src)
{
    int j = 0;

    for (j = 0; src[j] != '\0'; j++) {
        if (src[j] == '\'' || src[j] == '`' || src[j] == '"')
            break;
    }
    return j;
}

static char *check_extract(char *src, int j, int l, int pos)
{
    char *result = NULL;

    if (tab[j][l] == '\'')
        result = extract(&src[pos], '\'', '\'');
    if (tab[j][l] == '`')
        result = extract(&src[pos], '`', '`');
    if (tab[j][l] == '"')
        result = extract(&src[pos], '"', '"');
    return result;
}

char *process_quotes(char *src, int *c, int *i, int *k)
{
    int j = *i;
    int l = *c;
    int pos = find_char(*i, tab);
    char *result = NULL;

    if (count_c(&src[pos], tab[j][l]) == 1)
        result = cleaner(tab[j]);
    else {
        result = check_extract(src, j, l, pos);
        while (tab[*i + 1] != NULL &&
            tab[*i + 1][find_pos(tab[*i + 1])] != tab[j][l])
            (*i)++;
        if (tab[*i + 1] != NULL)
            (*i)++;
    }
    (*k)++;
    return result;
}

char **my_str_to_word_array1(char *src, char c, char b)
{
    int k = 0;
    int i = 0;
    int j = 0;
    char **array = NULL;

    tab = split_str(src, c, b);
    array = malloc(sizeof(char *) * (count_words(tab) + 1));
    for (; tab[i] != NULL; i++) {
        j = find_pos(tab[i]);
        if (tab[i][j] == '\'' || tab[i][j] == '`' || tab[i][j] == '"')
            array[k] = process_quotes(src, &j, &i, &k);
        else {
            array[k] = cleaner(tab[i]);
            k++;
        }
    }
    array[k] = NULL;
    return array;
}
