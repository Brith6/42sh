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

int ctrl_w(int *index, int *cursor_pos, char buffer[])
{
    char str[BUFFER_SIZE];
    int i = 0;

    if (*index >= *cursor_pos && *cursor_pos >= 0) {
        cut_length = *cursor_pos;
        strncpy(cut_buffer, buffer, cut_length);
        cut_buffer[cut_length] = '\0';
        for (i = 0; i < *index - cut_length; i++)
            str[i] = buffer[i + cut_length];
        str[i] = '\0';
        for (; *cursor_pos != 0;)
            take_line(buffer, cursor_pos, index, 'c');
        sweep_buffer(buffer);
        for (int i = 0; str[i] != '\0'; i++)
            append_into_buffer(index, cursor_pos, buffer, str[i]);
        ctrl_a(cursor_pos);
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
