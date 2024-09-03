/*
** EPITECH PROJECT, 2024
** ctrl_functions
** File description:
** ctrl_function
*/

#include "../include/my.h"

int ctrl_a(int *cursor_pos)
{
    if (*cursor_pos > 0) {
        *cursor_pos = 0;
        printf("\033[3G");
    }
    return 0;
}

int ctrl_e(int *cursor_pos, int *index)
{
    if (*cursor_pos < *index) {
        *cursor_pos = *index;
        printf("\033[%dG", *cursor_pos + 1);
    }
    return 0;
}

int another_switch_case(char buffer[], int *cursor_pos, int *index, char key)
{
    switch (key) {
    case 11:
        ctrl_k(index, cursor_pos, buffer);
        break;
    case 25:
        ctrl_y(index, cursor_pos, buffer);
        break;
    case 23:
        ctrl_w(index, cursor_pos, buffer);
        break;
    default:
        append_into_buffer(index, cursor_pos, buffer, key);
    }
}

int ctrl_functions(char buffer[], int *cursor_pos, int *index, char key)
{
    switch (key) {
    case 1:
        ctrl_a(cursor_pos);
        break;
    case 5:
        ctrl_e(cursor_pos, index);
        break;
    case 27:
        redirection_key(cursor_pos, index, buffer);
        break;
    default:
        another_switch_case(buffer, cursor_pos, index, key);
    }
    return 0;
}

int line_edition(char buffer[], int *cursor_pos, int *index, char key)
{
    if (key == '\n') {
        printf("\n");
        *index = 0;
        *cursor_pos = 0;
        up_down = history->last;
        return 1;
    } else if (key == 127) {
        backspace(buffer, cursor_pos, index, key);
    } else {
        ctrl_functions(buffer, cursor_pos, index, key);
    }
    return 0;
}
