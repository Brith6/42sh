/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** main.c
*/

#include "../include/my.h"
history_t *history;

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
    int echo = 0;

    if (ac > 1)
        return file_dir(av[1]);
    list = malloc(sizeof(list_t *));
    *list = NULL;
    while (env[i] != NULL) {
        first_push_back(list, my_strdup(env[i]));
        i++;
    }
    i = split_command_line(path, env, echo);
    free_tab(path);
    return i;
}

int main(int ac, char **av, char **env)
{
    char **path = find_path(env);

    check = 0;
    k = 0;
    pid = NULL;
    history = initialise_history();
    append_to_history(&history, "fin");
    return main_content(ac, av, env, path);
}
