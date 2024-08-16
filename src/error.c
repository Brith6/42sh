/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** c file
*/

#include "../include/my.h"

int invalid_key(char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (!(97 <= str[0] && str[0] <= 122) &&
            !(65 <= str[0] && str[0] <= 90) && str[0] != '_') {
            write(2, "setenv: Variable name ", 22);
            write(2, "must begin with a letter.\n", 26);
            return 1;
        }
        if (!(97 <= str[i] && str[i] <= 122) &&
            !(65 <= str[i] && str[i] <= 90) &&
            !(48 <= str[i] && str[i] <= 57) && str[i] != '_' && i != 0) {
            write(2, "setenv: Variable name ", 22);
            write(2, "must contain alphanumeric characters.\n", 38);
            return 1;
        }
        i++;
    }
    return 0;
}

static void my_putchar(char c)
{
    write(1, &c, 1);
}

void my_put_nbr(long long int nb)
{
    if (nb >= 0 && nb < 10) {
        my_putchar(nb + '0');
    }
    if (nb < 0) {
        my_putchar('-');
        my_put_nbr(nb * (- 1));
    }
    if (nb >= 10) {
        my_put_nbr(nb / 10);
        my_put_nbr(nb % 10);
    }
}

int for_exit(char **tab, int echo)
{
    if (my_strcmp(tab[0], "exit") == 0) {
        free_tab(tab);
        write(1, "exit\n", 5);
        return echo;
    }
    return 0;
}

int disp_echo(int echo)
{
    my_put_nbr(echo);
    write(1, "\n", 1);
    write(1, "$>", 2);
}

char *concat_string(char *dest, char *src, int n)
{
    value_t d = {0, 0, 0};
    char *str = malloc(sizeof(char) * (n + 1));

    while (src[d.n] != '\0') {
        str[d.k] = src[d.n];
        d.k++;
        d.n++;
    }
    if (dest == NULL) {
        str[d.k] = '\0';
        return str;
    }
    while (dest[d.j] != '\0') {
        str[d.k] = dest[d.j];
        d.k++;
        d.j++;
    }
    str[d.k] = '\0';
    return str;
}
