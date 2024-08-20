/*
** EPITECH PROJECT, 2024
** mini_printf
** File description:
** mini_printf
*/

#include "../include/my.h"

void condition(va_list i, int j, char const *str)
{
    if (str[j + 1] == '%')
        my_putchar('%');
    if (str[j + 1] == 'd' || str[j + 1] == 'i')
        my_putnbr(va_arg(i, int));
    if (str[j + 1] == 'c')
        my_putchar((char)va_arg(i, int));
    if (str[j + 1] == 's')
        my_putstr(va_arg(i, char *));
}

int mini_printf(const char *format, ...)
{
    va_list i;
    int j = 0;

    va_start(i, format);
    while (format[j] != '\0') {
        if (format[j] == '%') {
            condition(i, j, format);
            j++;
        } else {
            my_putchar(format[j]);
        }
        j++;
    }
    va_end(i);
    return 0;
}
