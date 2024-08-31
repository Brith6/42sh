/*
** EPITECH PROJECT, 2024
** B-PSU-42sh
** File description:
** globe.c
*/
#include "../include/my.h"
#include <glob.h>

int len_t(char *const *tab)
{
    int i = 0;

    if (tab == NULL)
        return 0;
    while (tab[i] != NULL)
        i++;
    return i;
}

char **new_exec_table(char **old, char **news)
{
    int lenght = len_t(old) + len_t(news);
    char **new_container = malloc(sizeof(char *) * (lenght));
    int j = 0;

    if (news == NULL)
        return NULL;
    for (int k = 0; old[k] != NULL; k++){
        if (check_if_globbing(old[k]))
            continue;
        new_container[j] = strdup(old[k]);
        j++;
    }
    for (int c = 0; news[c] != NULL; c++){
        if (news[c] != NULL){
            new_container[j] = my_strdup(news[c]);
            j++;
        }
    }
    new_container[j] = NULL;
    return new_container;
}

char **table_without(char **instruction)
{
    glob_t my_glob;
    char **tab = instruction;
    int off = 0;

    my_glob.gl_pathv = NULL;
    my_glob = globbings(tab, off);
    tab = new_exec_table(tab, my_glob.gl_pathv);
    if (my_glob.gl_pathv[0] == NULL){
        printf("%s: No match.\n", instruction[0]);
        max = 1;
        return NULL;
    }
    return tab;
}

char **globbing_table(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++)
        if (check_if_globbing(tab[i])){
            tab = table_without(tab);
            break;
        }
    return tab;
}

int find_and(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '&' && str[i + 1] == '&')
            return 1;
    return 0;
}
