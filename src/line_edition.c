/*
** EPITECH PROJECT, 2024
** line edition
** File description:
** line edition
*/

#include "../include/my.h"

int cut_length;
char cut_buffer[BUFFER_SIZE];

int ctrl_k(int *index, int *cursor_pos, char buffer[])
{
    if (*index > *cursor_pos) {
        cut_length = *index - *cursor_pos;
        for (int i = 0; i < cut_length; i++) {
            cut_buffer[i] = buffer[*cursor_pos + i];
        }
        cut_buffer[cut_length] = '\0';
        for (int i = *cursor_pos; i < *index; i++) {
            buffer[i] = buffer[i + cut_length];
        }
        buffer[*index - cut_length] = '\0';
        *index -= cut_length;
        printf("\033[s\033[K");
        print_char(*cursor_pos, *index, buffer);
        printf("\033[u");
    }
    return 0;
}

int ctrl_y(int *index, int *cursor_pos, char buffer[])
{
    if (*index + cut_length < BUFFER_SIZE - 1) {
        for (int i = *index; i >= *cursor_pos; i--) {
            buffer[i + cut_length] = buffer[i];
        }
        for (int i = 0; i < cut_length; i++) {
            buffer[*cursor_pos + i] = cut_buffer[i];
        }
        *index += cut_length;
        *cursor_pos += cut_length;
        buffer[*index] = '\0';
        print_char(*cursor_pos - cut_length, *index, buffer);
    }
    return 0;
}

int init_buffer(void)
{
    cut_length = 0;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        cut_buffer[i] = 0;
    }
    return 0;
}

int return_line_command(char buffer[], int *index, int *cursor_pos)
{
    char c;
    int x = 0;

    while (1) {
        c = getchar();
        x = line_edition(buffer, cursor_pos, index, c);
        if (x == 1)
            return x;
    }
    return 0;
}
