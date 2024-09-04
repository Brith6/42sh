/*
** EPITECH PROJECT, 2024
** inibitors.c
** File description:
** inibitor functions
*/

#include "../include/my.h"

int count_words(char **tab)
{
    int i = 0;

    for (; tab[i] != NULL; i++);
    return i;
}

int find_char(int i, char **tab)
{
    int pos = 0;

    for (int j = 0; j < i; j++)
        pos += strlen(tab[j]) + 1;
    return pos;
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

char *process_quotes(char *src, char **tab, int *i, int *k)
{
    int j = *i;
    int pos = find_char(*i, tab);
    char *result = NULL;

    if (tab[*i][0] == '\'')
        result = extract(&src[pos], '\'', '\'');
    if (tab[*i][0] == '`')
        result = extract(&src[pos], '`', '`');
    if (tab[*i][0] == '"')
        result = extract(&src[pos], '"', '"');
    while (tab[*i + 1] != NULL &&
        tab[*i + 1][strlen(tab[*i + 1]) - 1] != tab[j][0])
        (*i)++;
    if (tab[*i + 1] != NULL)
        (*i)++;
    (*k)++;
    return result;
}

char **my_str_to_word_array1(char *src, char c, char b)
{
    int k = 0;
    int i = 0;
    char **tab = split_str(src, c, b);
    char **array = malloc(sizeof(char *) * (count_words(tab) + 1));

    for (; tab[i] != NULL; i++) {
        if (tab[i][0] == '\'' || tab[i][0] == '`' || tab[i][0] == '"')
            array[k] = process_quotes(src, tab, &i, &k);
        else {
            array[k] = tab[i];
            k++;
        }
    }
    if (tab[i] == NULL)
        array[k] = NULL;
    return array;
}
