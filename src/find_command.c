/*
** EPITECH PROJECT, 2024
** MINISHELL1
** File description:
** find comand in /bin
*/

#include "../include/my.h"

list_t **list;
int echo;

int file_dir(char *path)
{
    struct stat data;

    stat(path, &data);
    if ((S_IFMT & data.st_mode) == S_IFREG)
        return 1;
    if ((S_IFMT & data.st_mode) == S_IFDIR)
        return 0;
    else {
        write(2, path, my_strlen(path));
        write(2, ": No such file or directory.\n", 29);
        return 1;
    }
}

char **find_path(char **env)
{
    int i = 0;
    char **tab = NULL;

    while (env[i] != NULL) {
        if (my_strncmp(env[i], "PATH", 4) == 0) {
            tab = my_str_to_line_array(env[i]);
            return tab;
        }
        i++;
    }
    return NULL;
}

static void my_free(char *line, char *str, char **path)
{
    write(1, "exit\n", 5);
    free(line);
    free(str);
    free_tab(path);
    free_list(list);
}

int dir_cond(char **tab)
{
    write(2, tab[0], my_strlen(tab[0]));
    write(2, ": Permission denied.\n", 21);
}

static int command_is_dir_or_bin(char **tab, char **env, char *str)
{
    DIR *p = opendir(tab[0]);

    if (p != NULL) {
        dir_cond(tab);
        return 1;
    }
    if (tab[0] == NULL || tab[0][0] == '\0')
        write(1, "$>", 2);
    if (tab[0][0] == '/')
        return simple_exec(tab[0], tab, env, str);
    if (find_slash(tab[0]) == 1) {
        if (p != NULL) {
            write(2, tab[0], my_strlen(tab[0]));
            write(2, ": Permission denied.\n", 21);
            exit(1);
        } else
            return execute_command(tab[0], tab, env, str);
    }
    return -1;
}

static int my_echo(char **tab, char **env, char **path, char *str)
{
    int result = command_is_dir_or_bin(tab, env, str);

    if (result != -1)
        return result;
    if (my_strcmp(tab[0], "repeat") == 0) {
        repeat = 1;
        return repeat_command(tab, env, path, str);
    }
    return command_options(tab, env, path, str);
}

int my_getline(char **env, char **tab, char **path, char *str)
{
    if (for_cut(tab, echo) == 1)
        return 0;
    if (my_strcmp(tab[0], "exit") == 0) {
        free_tab(tab);
        free_tab(path);
        write(1, "exit\n", 5);
        exit(0);
    }
    echo = my_echo(tab, env, path, str);
    return echo;
}

char *find_command(char *str, char **env, char **path)
{
    int i = 1;
    char *command = NULL;

    while (path[i] != NULL) {
        command = my_strcat(path[i], str);
        if (access(command, F_OK) == 0)
            return command;
        i++;
    }
    free(command);
    return NULL;
}
