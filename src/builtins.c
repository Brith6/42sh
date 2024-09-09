/*
** EPITECH PROJECT, 2024
** minishell1
** File description:
** cd
*/

#include "../include/my.h"

static char *old;
static int prev;

int is_dir(char *path)
{
    int n = 0;

    n = open(path, O_RDONLY);
    if (n > 0) {
        write(2, path, my_strlen(path));
        write(2, ": Not a directory.\n", 19);
        return 1;
    }
    return 0;
}

static char *save_pwd(char *save, char **env, int i)
{
    save = getcwd(save, 1024);
    return save;
}

static char **save_reper(char *str, char **env)
{
    char *reper = NULL;
    char *reper1 = NULL;

    chdir(str);
    reper = getcwd(reper, 1024);
    reper = my_strcat("PWD=", reper);
    reper1 = my_strcat("OLDPWD=", old);
    env = change_env(env, reper, reper1);
    return env;
}

int change_root_dir(char **env)
{
    char *str = NULL;
    char *cpy = NULL;
    int i = 0;

    old = getcwd(old, 1024);
    while (env[i] != NULL) {
        if (my_strncmp(env[i], "HOME", 4) == 0) {
            str = my_strdup(&env[i][5]);
            break;
        }
        i++;
    }
    env = save_reper(str, env);
    return i;
}

int change_prev_dir(char **env)
{
    char *reper1 = NULL;

    if (old == NULL || prev == 0) {
        write(2, ": No such file or directory.\n", 29);
        return 1;
    }
    reper1 = my_strdup(old);
    old = getcwd(old, 1024);
    env = save_reper(reper1, env);
    return 0;
}

static void writing(char *str)
{
    write(2, str, my_strlen(str));
    write(2, ": ", 2);
}

int basic_cd(char *str, char **env)
{
    char *reper = NULL;
    char *reper1 = NULL;

    old = getcwd(old, 1024);
    if (chdir(str) == -1) {
        writing(str);
        if (errno == ENOTDIR) {
            write(2, "Not a directory.\n", 17);
            return 1;
        }
        write(2, "No such file or directory.\n", 27);
        return 1;
    }
    reper = getcwd(reper, 1024);
    reper = my_strcat("PWD=", reper);
    reper1 = my_strcat("OLDPWD=", old);
    env = change_env(env, reper, reper1);
    prev++;
    return 0;
}

int change_dir(char **tab, char **env)
{
    if (tab[1] == NULL || tab[1][0] == '\0') {
        change_root_dir(env);
        return 0;
    }
    if (tab[2] != NULL) {
        write(2, "cd: Too many arguments\n", 23);
        return 1;
    }
    if (my_strcmp(tab[1], "-") == 0)
        return change_prev_dir(env);
    if (my_strcmp(tab[1], "~") == 0) {
        change_root_dir(env);
        return 0;
    }
    if (tab[2] == NULL)
        return basic_cd(tab[1], env);
    return 1;
}
