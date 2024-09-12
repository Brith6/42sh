/*
** EPITECH PROJECT, 2024
** B-PSU-42sh
** File description:
** tobiluis cranuis alias
*/

#include "../include/my.h"
static int count;
int n_ligne(char *str, char c)
{
    int i = 0;
    int j = 0;

    while (str[i] != '\0'){
        if (str[i] == c || str[i] == '>' || str[i] == '<' || str[i] == ';')
            j++;
        i++;
    }
    return j;
}

char **tok_word(char *str, char *sep, char c)
{
    char **map;
    char *token;
    int i = 0;
    char *replace = my_strdup(str);

    if (str == NULL)
        return NULL;
    map = malloc(sizeof(char *) * (n_ligne(str, c) + 2));
    token = strtok(replace, sep);
    if (token != NULL){
        while (token != NULL){
            map[i] = my_strdup(token);
            token = strtok(NULL, sep);
            i++;
        }
        map[i] = NULL;
    } else {
        map = NULL;
    }
    return map;
}

static int checker(char *str)
{
    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] == ' ')
            return 1;
    }
    return 0;
}

alias_t *add_to_alias(alias_t **list, char *str, char *aliases)
{
    alias_t *new = malloc(sizeof(alias_t));
    alias_t *temp = *list;

    new->cmd = strdup(str);
    new->check = checker(aliases);
    new->next = NULL;
    new->aliases = strdup(aliases);
    if (*list == NULL){
        *list = new;
        return new;
    }
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = new;
    return *list;
}

static int hap(alias_t *before, alias_t *del)
{
    alias_t *temp;

    temp = del;
    before->next = del->next;
}

int delete_in_list_d(alias_t **begin, char *ref)
{
    alias_t *del = (*begin);
    alias_t *before = (*begin);
    alias_t *temp = (*begin);

    if (*begin == NULL)
        return 0;
    if (my_strcmp(del->cmd, ref) == 0){
        (*begin) = del->next;
        return 0;
    }
    while (del != NULL){
        if (my_strcmp(del->cmd, ref) == 0){
            hap(before, del);
            return 0;
        }
        before = del;
        del = del->next;
    }
    return 0;
}

static alias_t **from_list_to_array(void)
{
    int i = 0;
    alias_t **double_array;

    for (alias_t *temp = alias; temp != NULL; temp = temp->next)
        i++;
    count = i;
    double_array = (malloc(sizeof(alias_t *) * (i + 1)));
    i = 0;
    for (alias_t *temp = alias; temp != NULL; temp = temp->next){
        double_array[i] = temp;
        i++;
    }
    double_array[i] = NULL;
    return double_array;
}

static void from_array_to_linked_list(alias_t **arr)
{
    alias_t *new_alias = NULL;

    for (int i = 0; arr[i] != NULL; i++)
        new_alias = add_to_alias(&new_alias, arr[i]->cmd, arr[i]->aliases);
    alias = new_alias;
}

int aliases_path(char **cmd)
{
    char *all_params = malloc(sizeof(char) * 1);
    alias_t **alias_array;

    par = 0;
    all_params[0] = '\0';
    for (int i = 2; cmd[i] != NULL; i++){
        all_params = my_strcat(all_params, cmd[i]);
        if (cmd[i + 1] != NULL){
            all_params = my_strcat(all_params, " ");
            par = 1;
        }
    }
    if (len(cmd) < 3)
        return 0;
    delete_in_list_d(&alias, cmd[1]);
    alias = add_to_alias(&alias, cmd[1], all_params);
    alias_array = from_list_to_array();
    sorted_list(alias_array, count);
    from_array_to_linked_list(alias_array);
    return 0;
}
