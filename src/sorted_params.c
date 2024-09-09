/*
** EPITECH PROJECT, 2024
** sorted_params.c
** File description:
** sorted_params.c
*/
#include <unistd.h>
#include <stdio.h>
#include "../include/my.h"
void swap(alias_t **s1, alias_t **s2)
{
    alias_t *s3 = *s1;

    *s1 = *s2;
    *s2 = s3;
}

int counter(char *s1)
{
    int i = 0;

    while (s1[i] != '\0'){
        i++;
    }
    return i;
}

int my_comp(char *s1, char *s2)
{
    int i = counter(s1);
    int j = counter(s2);
    int ref = (i < j) ? j : i;
    int k = 0;

    while (k < ref){
        if (s1[k] != s2[k])
            return s1[k] - s2[k];
        k++;
    }
    return 0;
}

static void cut_sorted_list(alias_t **av, int ac, int i, int j)
{
    if (av[j + 1] == NULL)
        return;
    if (my_comp(av[j]->cmd, av[j + 1]->cmd) > 0)
        swap(&av[j], &av[j + 1]);
}

void sorted_list(alias_t **av, int ac)
{
    int i = 0;
    int j = 0;

    while (i < ac){
        j = 0;
        while (j < ac - i){
            cut_sorted_list(av, ac, i, j);
            j++;
        }
        i++;
    }
}
