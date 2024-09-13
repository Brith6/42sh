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
    return;
}

void sigtstp_handler(int sig)
{
    return;
}

int sig_handler(void)
{
    struct sigaction sa;

    sa.sa_handler = sigchld_handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGCHLD, &sa, NULL);
    sa.sa_handler = sigint_handler;
    sigaction(SIGINT, &sa, NULL);
    sa.sa_handler = sigtstp_handler;
    sigaction(SIGTSTP, &sa, NULL);
    return 0;
}
