/*
** EPITECH PROJECT, 2024
** handle_sig
** File description:
** handle signal
*/

#include "../include/my.h"

void sigchld_handler(int sig)
{
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void sigint_handler(int sig)
{
    printf("\n");
    return;
}

void sigtstp_handler(int sig)
{
    printf("\n");
    is_suspended = 1;
    return;
}

int sig_handler(void)
{
    struct sigaction sa;
    struct sigaction sigint;

    sigint.sa_handler = sigint_handler;
    sigaction(SIGINT, &sigint, NULL);
    sa.sa_handler = sigtstp_handler;
    sigaction(SIGTSTP, &sa, NULL);
    return 0;
}
