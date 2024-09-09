/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** c file
*/

#include "../include/my.h"

char **sv;
int repeat;

static char **save_env(char **env)
{
    int i = 0;

    while (env[i] != NULL)
        i++;
    sv = malloc(sizeof(char *) * (i + 1));
    i = 0;
    while (env[i] != NULL) {
        sv[i] = my_strdup(env[i]);
        i++;
    }
    sv[i] = NULL;
    return sv;
}

int execute_command(char *command, char **tab, char **env, char *str)
{
    if (command != NULL){
        return execute(command, tab, env, str);
    } else {
        write(2, tab[0], my_strlen(tab[0]));
        write(2, ": Command not found.\n", 21);
        if (repeat != 1)
            free_tab(tab);
        tab = NULL;
        return 1;
    }
}

int set_env(char **tab, char **env, list_t **list)
{
    if (len(tab) > 3) {
        write(2, "setenv: Too many arguments.\n", 28);
        return 1;
    }
    if (tab[1] == NULL) {
        disp_env(env);
        return 0;
    }
    if (invalid_key(tab[1]) == 1)
        return 1;
    env = my_setenv(env, tab, list);
    sv = save_env(env);
    tab = NULL;
    return 0;
}

int unset_env(char **tab, char **env, list_t **list)
{
    if (tab[1] == NULL) {
        write(2, "unsetenv: Too few arguments.\n", 29);
        return 1;
    }
    env = my_unsetenv(env, tab, list);
    sv = save_env(env);
    free_tab(tab);
    tab = NULL;
    return 0;
}

static int is_builtin(char **tab, char **env, char **path)
{
    if (my_strcmp(tab[0], "unalias") == 0 && len(tab) >= 1)
        return unalias_path(tab);
    if (my_strcmp(tab[0], "alias") == 0 && len(tab) == 1)
        return alias_without_params();
    if (my_strcmp(tab[0], "alias") == 0 && len(tab) > 1)
        return aliases_path(tab);
    tab = tab_modifier(tab, 0);
    if (my_strcmp(tab[0], "where") == 0 || my_strcmp(tab[0], "which") == 0)
        return where_which_command(tab, env, path);
    if (my_strcmp(tab[0], "cd") == 0)
        return change_dir(tab, env);
    if (my_strcmp(tab[0], "env") == 0)
        return disp_env(env);
    if (my_strcmp(tab[0], "setenv") == 0)
        return set_env(tab, env, list);
    if (my_strcmp(tab[0], "unsetenv") == 0)
        return unset_env(tab, env, list);
    if (my_strcmp(tab[0], "history") == 0)
        return display_history(history);
    return 2;
}

static int result_values(char **tab, char **env, char **path, int size)
{
    int result = 0;

    result = local_variables_commands(tab);
    if (result != 2)
        return result;
    result = is_builtin(tab, env, path);
    if (result != 2)
        return result;
    else if (path == NULL)
        return 0;
    return 2;
}

int command_options(char **tab, char **env, char **path, char *st)
{
    char *command = NULL;
    char *str = NULL;
    int result = 0;
    int size = 0;

    cmpt = 0;
    tab = globbing_table(tab);
    if (max == 1){
        max = 0;
        return 0;
    }
    result = result_values(tab, env, path, size);
    if (al_one)
        tab = cmd;
    if (result != 2)
        return result;
    str = my_strcat("/", tab[0]);
    command = find_command(str, env, path);
    return execute_command(command, tab, env, st);
}

int disp_env(char **env)
{
    int i = 0;

    if (sv == NULL) {
        while (env[i] != NULL) {
            write(1, env[i], my_strlen(env[i]));
            write(1, "\n", 1);
            i++;
        }
    } else {
        while (sv[i] != NULL) {
            write(1, sv[i], my_strlen(sv[i]));
            write(1, "\n", 1);
            i++;
        }
    }
    return 0;
}
