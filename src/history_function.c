/*
** EPITECH PROJECT, 2024
** history
** File description:
** history function
*/

#include "../include/my.h"

history_t *initialise_history(void)
{
    history_t *list = NULL;

    list = malloc(sizeof(history_t));
    list->first = NULL;
    list->last = NULL;
    list->i = 0;
    return list;
}

int condition_history(history_t **list, request_t **now)
{
    if ((*now)->next == NULL) {
        if ((*now)->previous == NULL) {
            (*list)->first = NULL;
            (*list)->last = NULL;
            return 0;
        }
        (*list)->last = (*now)->previous;
        (*list)->last->next = NULL;
    } else if ((*now)->previous == NULL) {
        (*list)->first = (*now)->next;
        (*list)->first->previous = NULL;
    } else {
        (*now)->next->previous = (*now)->previous;
        (*now)->previous->next = (*now)->next;
    }
    return 1;
}
