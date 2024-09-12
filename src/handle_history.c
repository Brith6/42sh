/*
** EPITECH PROJECT, 2024
** handle_history
** File description:
** handle history
*/

#include "../include/my.h"

int search_to_line(char *s)
{
    int k = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] != ' ' && s[i] != '\t' &&
            s[i] != '!' && k == 0)
            return k;
        if (s[i] == '!') {
            s[i] = ' ';
            k++;
        }
    }
    return k;
}

char *handle_history(char *s)
{
    int i = 0;
    int x = 0;

    x = search_to_line(s);
    s = cleanspace(s);
    s = clean(s);
    if (x == 2)
        return replace_to_history(&history, -2, NULL);
    else if (x == 1) {
        i = atoi(s);
        i = (i == 0) ? -5 : i;
        return replace_to_history(&history, i, s);
    } else {
        replace_to_history(&history, -1, s);
        return s;
    }
}
