/*
** EPITECH PROJECT, 2024
** deativate_chars
** File description:
** deactivate chars into the terminal
*/
#include "../include/my.h"

int print_char(int i, int j, char *buffer)
{
    for (int x = i; x < j; x++) {
        printf("%c", buffer[x]);
    }
    return 0;
}

int deactivate_chars(void)
{
    int x = 0;
    struct termios term;

    x = tcgetattr(STDIN_FILENO, &term);
    if (x == -1) {
        perror("");
        exit(EXIT_FAILURE);
    }
    term.c_lflag &= ~(ICANON | ECHO);
    x = tcsetattr(STDIN_FILENO, TCSANOW, &term);
    if (x == -1) {
        perror("");
        exit(EXIT_FAILURE);
    }
    return 0;
}
