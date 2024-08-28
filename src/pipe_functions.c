/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

int j;

static int close_loop(void)
{
    for (int i = 0; i < (k - 1); i++) {
        if (pipe_tab[i][0] != -1)
            close(pipe_tab[i][0]);
        if (pipe_tab[i][1] != -1)
            close(pipe_tab[i][1]);
    }
}

int wait_process(void)
{
    int status = 0;

    if (k == 2)
        close(pipe_tab[0][1]);
    else
        close_loop();
    for (int i = 0; i < k; i++) {
        waitpid(pid[i], &status, 0);
        if (WIFEXITED(status) != true) {
            output(status);
            return (WEXITSTATUS(status));
        }
    }
    free_pipe_tab();
    p = 0;
    return (WEXITSTATUS(status));
}

int execute1(char *command, char **tab, char **env, char *str)
{
    int status = 0;

    if (check == 1)
        return execute_first(command, tab, env, str);
    if (check == 2)
        return execute_mid(command, tab, env, str);
    if (check == 3)
        return execute_last(command, tab, env, str);
    return 0;
}

int execute_command1(char *command, char **tab, char **env, char *str)
{
    if (command != NULL)
        execute1(command, tab, env, str);
    else {
        write(2, tab[0], my_strlen(tab[0]));
        write(2, ": Command not found.\n", 21);
        free_tab(tab);
        tab = NULL;
        return 1;
    }
    return 0;
}

int command_options1(char **tab, char **env, char **path, char *str)
{
    char *command = NULL;
    char *str1 = NULL;

    if (my_strcmp(tab[0], "cd") == 0 || my_strcmp(tab[0], "setenv") == 0 ||
    my_strcmp(tab[0], "unsetenv") == 0)
        command = my_strdup(tab[0]);
    else {
        str1 = my_strcat("/", tab[0]);
        command = find_command(str1, env, path);
        free(str1);
    }
    tab = globbing_table(tab);
    if (max == 1){
        max = 0;
        return 0;
    }
    return execute_command1(command, tab, env, str);
}

static int my_echo1(char **tab, char **env, char **path, char *str)
{
    DIR *fold = opendir(tab[0]);

    if (fold != NULL) {
        dir_cond(tab);
        return 1;
    }
    if (tab[0] == NULL || tab[0][0] == '\0')
        write(1, "$>", 2);
    if (tab[0][0] == '/')
        return execute1(tab[0], tab, env, str);
    if (find_slash(tab[0]) == 1 && fold != NULL) {
        write(2, tab[0], my_strlen(tab[0]));
        write(2, ": Permission denied.\n", 21);
        exit(1);
    }
    if (find_slash(tab[0]) == 1 && fold == NULL)
        return handle_exec_error(tab[0]);
    return command_options1(tab, env, path, str);
}

int my_getline1(char **env, char **tab, char **path, char *str)
{
    if (for_cut(tab, echo) == 1)
        return 0;
    echo = my_echo1(tab, env, path, str);
    return echo;
}
