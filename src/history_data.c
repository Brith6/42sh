/*
** EPITECH PROJECT, 2024
** history
** File description:
** history
*/

#include "../include/my.h"

int append_to_history(history_t **list, char *data)
{
    request_t *new = NULL;

    new = malloc(sizeof(request_t));
    new->data = my_strdup(data);
    new->hour = returntime();
    new->id = (*list)->i;
    new->next = NULL;
    (*list)->i += 1;
    if ((*list)->last == NULL) {
        new->previous = NULL;
        (*list)->first = new;
        (*list)->last = new;
    } else {
        (*list)->last->next = new;
        new->previous = (*list)->last;
        (*list)->last = new;
    }
    return 0;
}

int delete_history(history_t **list)
{
    request_t *temp = NULL;
    request_t *t = NULL;

    temp = (*list)->first;
    while (temp != NULL) {
        t = temp;
        temp = temp->next;
        free(t->data);
        free(t);
        t = NULL;
    }
    free(*list);
    *list = NULL;
    return 0;
}

int display_history(history_t *list)
{
    request_t *now = NULL;

    now = list->first;
    while (now != NULL) {
        if (now->id != 0)
            printf("    %d   %s   %s\n", now->id, now->hour, now->data);
        now = now->next;
    }
    return 0;
}

int delete_request(history_t **list, int ref, char *data)
{
    char *temp = NULL;
    request_t *now = NULL;

    now = (*list)->first;
    while (now != NULL) {
        if (now->id == ref || strcmp(now->data, data) == 0) {
            condition_history(list, &now);
            free(now);
            return 1;
        }
        now = now->next;
    }
    return 0;
}

char *search_in_history(history_t **list, int id, char *data)
{
    request_t *now = NULL;

    if (list == NULL)
        return 0;
    now = (*list)->first;
    while (now != NULL) {
        if (id == now->id || strcmp(now->data, data) == 0)
            return now->data;
        now = now->next;
    }
    return NULL;
}
