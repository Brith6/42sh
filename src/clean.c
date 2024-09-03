/*
** EPITECH PROJECT, 2024
** clean
** File description:
** clean
*/

#include "../include/my.h"

int sweep_buffer(char buffer[])
{
    for (int i = 0; i < BUFFER_SIZE; i++) {
        buffer[i] = 0;
    }
    return 1;
}
