/*
** EPITECH PROJECT, 2024
** rebinding_function
** File description:
** rebinding function
*/

#include "../include/my.h"

int left(int *cursor_pos)
{
    if (*cursor_pos > 0) {
        *cursor_pos = *cursor_pos - 1;
        printf("\033[1D");
    }
    return 0;
}

int right(int *cursor_pos, int *index)
{
    if (*cursor_pos < *index) {
        *cursor_pos = *cursor_pos + 1;
        printf("\033[1C");
    }
    return 0;
}

int redirection_key(int *cursor_pos, int *index, char buffer[])
{
    getchar();
    switch (getchar()) {
    case 'A':
        put_key_up(cursor_pos, index, buffer);
        break;
    case 'B':
        put_key_down(cursor_pos, index, buffer);
        break;
    case 'D':
        left(cursor_pos);
        break;
    case 'C':
        right(cursor_pos, index);
        break;
    }
    return 0;
}

int backspace(char buffer[], int *cursor_pos, int *index, char key)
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
        print_char(*cursor_pos, *index, buffer);
        printf("\033[u");
    }
    return 0;
}

int append_into_buffer(int *index, int *cursor_pos, char buffer[], char key)
{
    if (*index < BUFFER_SIZE - 1) {
        for (int i = *index; i > *cursor_pos; i--) {
            buffer[i] = buffer[i - 1];
        }
        buffer[*cursor_pos] = key;
        buffer[*cursor_pos + 1] = 0;
        *index = *index + 1;
        *cursor_pos = *cursor_pos + 1;
        printf("\033[s\033[K");
        print_char(*cursor_pos - 1, *index, buffer);
        printf("\033[u\033[1C");
    }
    return 0;
}
