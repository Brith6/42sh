/*
** EPITECH PROJECT, 2024
** history
** File description:
** history
*/

#include "../include/my.h"

char *replace_to_history(history_t **list, int id, char *data)
{
    char *str = NULL;

    str = search_in_history(list, id, data);
    if (str != NULL) {
        delete_request(list, id, data);
        append_to_history(list, str);
        printf("%s\n", str);
        return str;
    }
    if (str == NULL && id == -1)
        append_to_history(list, data);
    if (id != - 1 && str == NULL) {
        printf("%d: Event not found.\n", id);
        return "\0";
    }
    return NULL;
}
