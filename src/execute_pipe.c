/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

static int p[2];

int cut(char *str2, char **tab2, char **env, pid_t pid2)
{
    if (pid2 == 0) {
        dup2(p[0], 0);
        close(p[0]);
        close(p[1]);
        execve(str2, tab2, env);
    }
    close(p[0]);
    close(p[1]);
}

int execute(char *str1, char *str2, char **env)
{
    char **tab1 = my_str_to_word_array(str1, ' ');
    char **tab2 = my_str_to_word_array(str2, ' ');
    pid_t pid1 = 0;
    pid_t pid2 = 0;
    int status = 0;

    pid1 = fork();
    if (pid1 == 0) {
        dup2(p[1], 1);
        close(p[0]);
        close(p[1]);
        execve(tab1[0], tab1, env);
    }
    pid2 = fork();
    cut(tab2[0], tab2, env, pid2);
    waitpid(pid1, &status, 0);
    waitpid(pid2, &status, 0);
    return 0;
}
