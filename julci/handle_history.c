/*
** EPITECH PROJECT, 2024
** handle_history
** File description:
** handle history
*/

#include "../include/my.h"

int search_to_line(char *s)
{
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '!') {
            s[i] = ' ';
            return 1;
        }
    }
    return 0;
}

char *handle_history(char *s)
{
    int x = 0;

    x = search_to_line(s);
    if (x == 1) {
        s = clean_space(s);
        s = clean(s);
        return replace_to_history(&history, atoi(s), s);
    } else {
        s = clean_space(s);
        s = clean(s);
        replace_to_history(&history, -1, s);
        return s;
    }
}
