/*
** EPITECH PROJECT, 2024
** history
** File description:
** history
*/

#include "../include/my.h"

char *return_lastnode_or_not(void)
{
    char *str = NULL;

    if (history->last == NULL)
        return "\0";
    str = strdup(history->last->data);
    printf("%s\n", str);
    delete_request(&history, -2, str);
    append_to_history(&history, str);
    return history->last->data;
}

char *event_error_msg(int id, char *data)
{
    if (id == -5) {
        printf("%s: Event not found.\n", data);
    } else
        printf("%d: Event not found.\n", id);
    return "\0";
}

char *update_history(history_t **list, int id, char *data, char *str)
{
    if (id != -1) {
        delete_request(list, -2, str);
        append_to_history(list, str);
        return str;
    }
    if (id == -1) {
        delete_request(list, -2, str);
        append_to_history(list, str);
        return str;
    }
}

char *replace_to_history(history_t **list, int id, char *data)
{
    char *str = NULL;

    if (id == -2)
        return return_lastnode_or_not();
    str = search_in_history(list, id, data);
    if (str != NULL)
        return update_history(list, id, data, str);
    if (str == NULL && id == -1) {
        append_to_history(list, data);
        return data;
    }
    if (id != - 1 && str == NULL)
        return event_error_msg(id, data);
    return NULL;
}
