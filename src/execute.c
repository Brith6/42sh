/*
** EPITECH PROJECT, 2024
** execute.c
** File description:
** c file
*/

#include "../include/my.h"

static char **loop_globe(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++)
        if (check_if_globbing(tab[i])){
            tab = table_without(tab);
            break;
        }
    return tab;
}

void output(int status)
{
    char *str = NULL;

    if (status == 136) {
        write(2, "Floating exception\n", 19);
        return;
    }
    str = strsignal(WTERMSIG(status));
    write(2, str, my_strlen(str));
    write(2, "\n", 1);
}

int for_errno(void)
{
    if (errno == ENOEXEC) {
        write(2, ": Exec format error. Binary file not executable.\n", 49);
        exit(1);
    }
    return 0;
}

int execute(char *command, char **tab, char **env, char *str)
{
    pid_t p = 0;
    int status = 0;

    if (str != NULL && (my_strcmp(str, "<") == 0 ||
        my_strcmp(str, "<<") == 0 ||
        my_strcmp(str, ">") == 0 || my_strcmp(str, ">>") == 0))
        return redirect(command, tab, env, str);
    p = fork();
    sig_handler();
    if (p == 0) {
        if (execve(command, tab, env) == -1)
            return handle_exec_error(command);
    } else {
        waitpid(p, &status, 0);
        if (WIFEXITED(status) != true)
            output(status);
        free(command);
        return (WEXITSTATUS(status));
    }
}

char **change_env(char **env, char *str, char *old)
{
    int i = 0;

    while (env[i] != NULL) {
        if (my_strncmp(env[i], "PWD", 3) == 0)
            env[i] = my_strdup(str);
        if (my_strncmp(env[i], "OLDPWD", 6) == 0)
            env[i] = my_strdup(old);
        i++;
    }
    return env;
}

int simple_exec(char *command, char **tab, char **env, char *str)
{
    pid_t p = 0;
    int status = 0;

    p = fork();
    if (p == 0) {
        tab = loop_globe(tab);
        for (int i = 0; tab[i] != NULL; i++)
            printf("%s\n", tab[i]);
        if (execve(command, tab, env) == -1) {
            write(2, command, my_strlen(command));
            for_errno();
            write(2, ": Command not found.\n", 21);
            exit(1);
        }
    } else {
        waitpid(p, &status, 0);
        if (WIFEXITED(status) != true)
            output(status);
        return (WEXITSTATUS(status));
    }
}
