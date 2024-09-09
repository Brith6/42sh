/*
** EPITECH PROJECT, 2024
** B-PSU-42sh
** File description:
** This function if for the tab_modifer
*/
#include "../include/my.h"
int if_alias;
char *line_ver(alias_t *temp, char **tab, int *size, int i)
{
    if (strcmp(temp->cmd, tab[i]) == 0){
        tab[i] = temp->aliases;
        if_alias = 1;
        al_one = 1;
        *size++;
        cmpt++;
    }
    return tab[i];
}

char **verif_alias(char **tab, int size)
{
    alias_t *temp = alias;

    if_alias = 0;
    if (alias == NULL || tab == NULL)
        return tab;
    for (int i = 0; tab[i] != NULL; i++){
        temp = alias;
        while (temp != NULL){
            tab[i] = line_ver(temp, tab, &size, i);
            temp = temp->next;
        }
    }
    return tab;
}

char **tab_modifier(char **tab, int size)
{
    int j = 0;
    char **temp;

    al_one = 0;
    if (alias == NULL)
        return tab;
    tab = verif_alias(tab, size);
    while (if_alias == 1)
        tab = verif_alias(tab, size);
    cmd = malloc(sizeof(char *) * (cmpt + len(tab) + 1));
    for (int i = 0; tab[i] != NULL; i++){
        temp = tok_word(tab[i], " ", ' ');
        for (int k = 0; temp[k] != NULL; k++){
            cmd[j] = strdup(temp[k]);
            j++;
        }
    }
    cmd[j] = NULL;
    return cmd;
}

int unalias_path(char **cmd)
{
    for (int i = 1; cmd[i] != NULL; i++)
        delete_in_list_d(&alias, cmd[i]);
    return 0;
}

int alias_without_params(void)
{
    alias_t *temp = alias;

    while (temp != NULL){
        printf("%s\t", temp->cmd);
        if (temp->check == 1){
            printf("(");
            printf("%s", temp->aliases);
            printf(")\n");
        } else {
            printf("%s\n", temp->aliases);
        }
        temp = temp->next;
    }
    return 0;
}
