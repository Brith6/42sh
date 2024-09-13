/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** main.c
*/

#include "../include/my.h"

char buffer[BUFFER_SIZE];
history_t *history;
request_t *up_down;
int cursor_pos;
int max;
int ver;
char **cmd;
int par;
int cmpt;
alias_t *alias;
int al_one;

int check_space(char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] != ' ' && str[i] != '\n')
            return 1;
    i++;
    }
    return 0;
}

static int check_inf_redirect_in_pipe(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == '<')
            return 1;
    return 0;
}

int check_inf_redirect_in_pipe1(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++)
        if (check_inf_redirect_in_pipe(tab[i]) == 1)
            return 1;
}

int handle_pipe_syntax_error(char **tab1)
{
    int i = 0;

    for (i = 0; tab1[i] != NULL; i++);
    if (((len(tab1) <= 2 && (tab1[0])[0] == '\0')) ||
        check_space(tab1[i - 1]) == 0) {
            write(2, "Invalid null command.\n", 22);
            return 1;
    }
    if (tab1[0][0] == '\0')
        return 2;
    if (check_inf_redirect_in_pipe1(tab1) == 1) {
            write(2, "Ambiguous input redirect.\n", 26);
            return 1;
    }
    return 0;
}

int main_content(int ac, char **av, char **env, char **path)
{
    int i = 0;

    if (ac > 1)
        return file_dir(av[1]);
    list = malloc(sizeof(list_t *));
    *list = NULL;
    local = malloc(sizeof(list_t *));
    *local = NULL;
    while (env[i] != NULL) {
        first_push_back(list, my_strdup(env[i]));
        i++;
    }
    i = split_command_line(path, env);
    free_tab(path);
    free_list(list);
    free_list(local);
    delete_history(&history);
    return i;
}

static void initialise_global_variables(void)
{
    al_one = 0;
    par = 0;
    ver = 0;
    alias = NULL;
    cmpt = 0;
    cmd = NULL;
    max = 0;
    check = 0;
    k = 0;
    s_and = 0;
    s_or = 0;
    repeat = 0;
    pid = NULL;
    cursor_pos = 0;
    if_alias = 0;
    f_or = 0;
    f_and = 0;
}

int main(int ac, char **av, char **env)
{
    char **path = find_path(env);

    sig_handler();
    initialise_global_variables();
    init_buffer();
    history = initialise_history();
    up_down = history->last;
    return main_content(ac, av, env, path);
}
