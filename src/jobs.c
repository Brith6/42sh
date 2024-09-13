/*
** EPITECH PROJECT, 2024
** jobs
** File description:
** jobs
*/

#include "../include/my.h"

int my_id;
int is_suspended;
int is_background;
process_t jobs[JOBS_NBR];

int init_jobs_table(void)
{
    int i = 0;

    is_suspended = 0;
    is_background = 0;
    my_id = 1;
    jobs[0].pid = -1;
}

static int fg_exec(int id)
{
    int sig = 0;

    if (0 > id || id > my_id) {
        printf("fg: No such job.\n");
        return 0;
    }
    kill(jobs[id].pid, SIGCONT);
    waitpid(jobs[id].pid, NULL, WUNTRACED);
    jobs[id].pid = -1;
    return 1;
}

static int bg_exec(int id)
{
    if (0 > id || id > my_id) {
        printf("bg: No such job.\n");
        return 0;
    }
    kill(jobs[id].pid, SIGCONT);
    jobs[id].status = CONTINUED;
}

static int get_id_by_pid(pid_t pid)
{
    int i = 0;

    for (i = 0; i <= my_id; i++) {
        if (jobs[i].pid == pid)
            return i;
    }
    return -1;
}

int print_jobs(char **tab)
{
    if (my_id == 1 || strcmp(tab[0], "jobs") != 0)
        return 2;
    for (int i = 1; i <= my_id; i++) {
        if (jobs[i].pid != -1)
            printf("[%d]\tSuspended\t%s", jobs[i].id, jobs[i].command);
    }
}

int add_jobs(pid_t pid, int status, char *command)
{
    jobs[my_id].pid = pid;
    jobs[my_id].status = status;
    strcpy(jobs[my_id].command, command);
    my_id++;
    return 0;
}

static int get_id_or_pid(char *s, int *x)
{
    int id = 0;

    if (s == NULL)
        return -1;
    if (s[0] == '%') {
        *x = -1;
        id = atoi(&s[1]);
        if (id != 0)
            return id;
    } else {
        *x = 0;
        id = atoi(s);
        if (id != 0)
            return id;
    }
    return -1;
}

int my_bg(char **tab)
{
    int x = 0;
    int id_pid = 0;

    if (strcmp(tab[0], "bg") == 0) {
        id_pid = get_id_or_pid(tab[1], &x);
        if (x == -1)
            id_pid = get_id_by_pid(id_pid);
        bg_exec(id_pid);
        return 1;
    }
    return 2;
}

int my_fg(char **tab)
{
    int x = 0;
    int id_pid = 0;

    if (strcmp(tab[0], "fg") == 0) {
        id_pid = get_id_or_pid(tab[1], &x);
        if (x == -1)
            id_pid = get_id_by_pid(id_pid);
        fg_exec(id_pid);
        return 1;
    }
    return 2;
}
