/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

int check;
int k;
pid_t *pid;
static size_t n;
static char *line;
int **pipe_tab;
int p;

void replace_tabulations_by_space(char *src)
{
    for (int i = 0; src[i] != '\0'; i++) {
        if (src[i] == '\t')
            src[i] = ' ';
    }
}

char *cleanspace(char *str)
{
    char *cpy = NULL;
    int i = 0;
    int j = 0;

    while ((str[i] == ' ' || str[i] == '\t') && str[i] != '\0')
        i++;
    cpy = malloc(sizeof(char) * (my_strlen(str) - i + 1));
    while (str[i] != '\0') {
        cpy[j] = str[i];
        j++;
        i++;
    }
    cpy[j] = '\0';
    return cpy;
}

static int find_pipe(char *str)
{
    int k = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|')
            k++;
    }
    return (k + 1);
}

static int check_null_command(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
    write(2, str, my_strlen(str));
    write(2, ": Command not found.\n", 21);
    write(1, "$>", 2);
    return 1;
}

static int check_pipe(char **tab1, char *str, char **path, char **env)
{
    char *str1 = NULL;
    char *str2 = NULL;
    int i = 0;

    if (k != 1) {
        pipe_tab = malloc(sizeof(int *) * (k - 1));
        pipe_tab = init(pipe_tab, (k - 1));
        str1 = cleanspace(str);
        str2 = clean(str1);
        tab1 = my_str_to_word_array(str2, '|');
        i = handle_pipe_syntax_error(tab1);
        if (i != 0)
            return i;
        pid = malloc(sizeof(pid_t) * k);
        for (int i = 0; i < k; i++)
            pid[i] = -1;
        echo = split1(env, tab1, path);
    }
    return echo;
}

static int split(int echo, char **tab, char **path, char **env)
{
    char **tab1 = NULL;
    char *str = NULL;

    for (int i = 0; tab[i] != NULL; i++) {
        k = find_pipe(tab[i]);
        if (k == 1) {
            tab1 = split_words(tab[i]);
            str = check_redirect(tab1);
            echo = my_getline(env, tab1, path, str);
        }
        echo = check_pipe(tab1, tab[i], path, env);
        if (echo == 2)
            return 2;
        if (echo == 1)
            return 1;
    }
    return echo;
}

int split1(char **env, char **tab, char **path)
{
    char **tab1 = NULL;
    char *save = NULL;
    int status = 0;
    char *str = NULL;

    for (int i = 0; tab[i] != NULL; i++) {
        tab1 = split_words(tab[i]);
        str = check_redirect(tab1);
        if (i == 0)
            check = 1;
        if (i != 0 && tab[i + 1] == NULL)
            check = 3;
        if (i != 0 && tab[i + 1] != NULL)
            check = 2;
        echo = my_getline1(env, tab1, path, str);
    }
    wait_process();
    return echo;
}

static void free_pid(void)
{
    check = 0;
    k = 0;
    if (pid != NULL) {
        free(pid);
        pid = NULL;
    }
    write(1, "$>", 2);
}

char **continue_in_split_command_line(char **tab, char *s)
{
    if (s[0] == '\0') {
        write(1, "$>", 2);
        return NULL;
    }
    replace_tab_space_by_semicolon(s, ';');
    tab = my_str_to_word_array(s, ';');
    if (tab[0][0] == '\0') {
        echo = check_null_command(s);
        return NULL;
    }
    return tab;
}

int split_command_line(char **path, char **env, int echo)
{
    char **tab = NULL;
    char *s = NULL;

    write(1, "$>", 2);
    while (getline(&line, &n, stdin) != -1) {
        s = handle_history(line);
        tab = continue_in_split_command_line(tab, s);
        if (tab == NULL)
            continue;
        echo = split(echo, tab, path, env);
        if (echo == 2)
            echo = check_null_command(s);
        free_pid();
    }
    return echo;
}
