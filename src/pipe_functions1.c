/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

void cut(char **tab, char **env)
{
    int state = 0;

    if (my_strcmp(tab[0], "cd") == 0) {
        state = change_dir(tab, env);
        exit(state);
    }
    if (my_strcmp(tab[0], "env") == 0) {
        state = disp_env(env);
        exit(state);
    }
    if (my_strcmp(tab[0], "setenv") == 0) {
        state = set_env(tab, env, list);
        exit(state);
    }
    if (my_strcmp(tab[0], "unsetenv") == 0) {
        state = unset_env(tab, env, list);
        exit(state);
    }
    return;
}

int handle_exec_error(char *command)
{
    write(2, command, my_strlen(command));
    for_errno();
    write(2, ": Command not found.\n", 21);
    free(command);
    command = NULL;
    return 1;
}

static int exec_builtins(char *command, char **tab, char **env, char *str)
{
    if (my_strcmp(tab[0], "cd") == 0 || my_strcmp(tab[0], "setenv") == 0 ||
        my_strcmp(tab[0], "unsetenv") == 0)
        cut(tab, env);
    if (my_strcmp(tab[0], "cd") != 0 && my_strcmp(tab[0], "setenv") != 0 &&
        my_strcmp(tab[0], "unsetenv") != 0 && execve(command, tab, env) == -1)
        return handle_exec_error(command);
    return 0;
}

int execute_first(char *command, char **tab, char **env, char *str)
{
    j = 0;
    p = 0;
    pipe(pipe_tab[p]);
    pid[j] = fork();
    if (pid[j] == 0) {
        dup2(pipe_tab[p][1], 1);
        close(pipe_tab[p][0]);
        if (str != NULL && (my_strcmp(str, ">") == 0 ||
        my_strcmp(str, ">>") == 0))
            return cut_redirect(command, tab, env, str);
        return exec_builtins(command, tab, env, str);
    } else
    j++;
    return 0;
}

int execute_mid(char *command, char **tab, char **env, char *str)
{
    int status = 0;

    p++;
    pipe(pipe_tab[p]);
    close(pipe_tab[p - 1][1]);
    pid[j] = fork();
    if (pid[j] == 0) {
        waitpid(pid[j - 1], &status, 0);
        dup2(pipe_tab[p - 1][0], 0);
        dup2(pipe_tab[p][1], 1);
        close(pipe_tab[p][0]);
        if (str != NULL && (my_strcmp(str, ">") == 0 ||
        my_strcmp(str, ">>") == 0))
            return cut_redirect(command, tab, env, str);
        return exec_builtins(command, tab, env, str);
    } else
        j++;
}

static int cut_execute_last(char *command, char **tab, char **env, char *str)
{
    if (str != NULL && (my_strcmp(str, ">") == 0 ||
    my_strcmp(str, ">>") == 0))
        return cut_redirect(command, tab, env, str);
    return exec_builtins(command, tab, env, str);
}

int execute_last(char *command, char **tab, char **env, char *str)
{
    int status = 0;

    close(pipe_tab[p][1]);
    pid[j] = fork();
    if (pid[j] == 0) {
        waitpid(pid[j - 1], &status, 0);
        if (j == 1) {
            dup2(pipe_tab[p][0], 0);
            close(pipe_tab[p][1]);
        }
        if (j != 1) {
            dup2(pipe_tab[p][0], 0);
            close(pipe_tab[p][1]);
        }
        return cut_execute_last(command, tab, env, str);
    }
    j = 0;
}
