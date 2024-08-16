/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

int cut_redirect(char *command, char **tab, char **env, char *str)
{
    char **tab1 = extract_command(tab);
    char *file = extract_filename(tab);
    int fd = 0;

    if (my_strcmp(str, ">") == 0) {
        fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, 0777);
        check_errno_value(file);
        dup2(fd, 1);
        close(fd);
    }
    if (my_strcmp(str, ">>") == 0) {
        fd = open(file, O_CREAT | O_WRONLY | O_APPEND, 0777);
        check_errno_value(file);
        dup2(fd, 1);
        close(fd);
    }
    inf_redirect(file, str);
    if (execve(command, tab1, env) == -1)
        return handle_exec_error(command);
    return 0;
}

int redirect(char *command, char **tab, char **env, char *str)
{
    pid_t p = 0;
    int status = 0;

    p = fork();
    if (p == 0)
        return cut_redirect(command, tab, env, str);
    else {
        waitpid(p, &status, 0);
        if (WIFEXITED(status) != true)
            output(status);
        free(command);
        return (WEXITSTATUS(status));
    }
    return 0;
}

int **init(int **pipe_tab, int i)
{
    for (int n = 0; n < i; n++) {
        pipe_tab[n] = malloc(sizeof(int) * 2);
        pipe_tab[n][0] = -1;
        pipe_tab[n][1] = -1;
    }
    return pipe_tab;
}

void free_pipe_tab(void)
{
    for (int i = 0; i < (k - 1); i++)
        free(pipe_tab[i]);
    free(pipe_tab);
}
