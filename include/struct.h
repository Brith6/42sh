/*
** EPITECH PROJECT, 2024
** struct.h
** File description:
** struct.h
*/

#ifndef STRUCT_H
    #define STRUCT_H

typedef struct request_s {
    int id;
    char *data;
    char *hour;
    struct request_s *next;
    struct request_s *previous;
} request_t;

typedef struct history_s {
    int i;
    request_t *first;
    request_t *last;
} history_t;

#endif
