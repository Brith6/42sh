/*
** EPITECH PROJECT, 2024
** up_down
** File description:
** up and down control
*/

#include "../include/my.h"

int take_line(char buffer[], int *cursor_pos, int *index, char key)
{
    if (*cursor_pos > 0) {
        for (int i = *cursor_pos - 1; i < *index - 1; i++) {
            buffer[i] = buffer[i + 1];
        }
        *index = *index - 1;
        buffer[*index] = '\0';
        *cursor_pos = *cursor_pos - 1;
        printf("\033[1D \033[1D");
        printf("\033[s\033[K");
        printf("\033[u");
    }
    return 0;
}

int put_key_up(int *cursor_pos, int *index, char buffer[])
{
    char *str = NULL;

    if (up_down == NULL)
        return 0;
    for (; *cursor_pos != 0;)
        take_line(buffer, cursor_pos, index, 'c');
    sweep_buffer(buffer);
    if (up_down->previous == NULL) {
        str = strdup(up_down->data);
    } else {
        str = strdup(up_down->previous->data);
        up_down = up_down->previous;
    }
    for (int i = 0; str[i] != '\0'; i++) {
        append_into_buffer(index, cursor_pos, buffer, str[i]);
    }
}

int put_key_down(int *cursor_pos, int *index, char buffer[])
{
    char *str = NULL;

    if (up_down == NULL)
        return 0;
    for (; *cursor_pos != 0;)
        take_line(buffer, cursor_pos, index, 'c');
    sweep_buffer(buffer);
    if (up_down->next == NULL) {
        return 0;
    } else {
        str = strdup(up_down->next->data);
        up_down = up_down->next;
    }
    for (int i = 0; str[i] != '\0'; i++) {
        append_into_buffer(index, cursor_pos, buffer, str[i]);
    }
}
