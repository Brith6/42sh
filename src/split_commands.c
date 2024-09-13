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

int find_pipe(char *str)
{
    int n = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|' && str[i + 1] != '|')
            n++;
    }
    return (n + 1);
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

int check_pipe(char **tab1, char *str, char **path, char **env)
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

static void free_pid(void)
{
    check = 0;
    k = 0;
    s_and = 0;
    s_or = 0;
    if (pid != NULL) {
        free(pid);
        pid = NULL;
    }
    write(1, "$>", 2);
}

static char *magic_condition(char **magic, char *str)
{
    for (int k = 0; magic[k] != NULL; k++)
        if (my_strstr(str, magic[k]) != NULL)
            str = strdup(magic[k]);
    return str;
}

static char **continue1_in_split_command_line(char **tab, char *s)
{
    char **magic = NULL;

    if (s[0] == '\0') {
        write(1, "$>", 2);
        return NULL;
    }
    replace_tab_space_by_semicolon(s, ';');
    tab = my_str_to_word_array(s, ';');
    magic = my_magic_array(s, ';', ';');
    for (int i = 0; tab[i] != NULL; i++)
        tab[i] = magic_condition(magic, tab[i]);
    if (tab[0][0] == '\0') {
        echo = check_null_command(s);
        return NULL;
    }
    return tab;
}

static int continue2_in_split_command_line(char *s)
{
    if (s_and == 1 && echo != 0) {
        s_and = 0;
        write(1, "$>", 2);
        return 1;
    }
    if (echo == 2) {
        echo = check_null_command(s);
    }
    free_pid();
    return 0;
}

int split_command_line(char **path, char **env)
{
    int index = 0;
    char **tab = NULL;
    char *s = NULL;

    write(1, "$>", 2);
    while (getline(&line, &n, stdin) != -1) {
        s = handle_history(line);
        tab = continue1_in_split_command_line(tab, s);
        if (tab == NULL)
            continue;
        echo = or_priority(tab, path, env);
        if (continue2_in_split_command_line(s) == 1)
            continue;
        f_or = 0;
        s_and = 0;
    }
    return echo;
}
