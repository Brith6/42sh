/*
** EPITECH PROJECT, 2024
** mysh2
** File description:
** mysh2
*/

#include "../include/my.h"

int check_errno_value(char *str)
{
    struct stat data;

    stat(str, &data);
    if ((S_IFMT & data.st_mode) != S_IFREG &&
    (S_IFMT & data.st_mode) != S_IFDIR) {
        write(2, str, my_strlen(str));
        write(2, ": No such file or directory.\n", 29);
        exit(1);
    }
    if (errno == EISDIR) {
        write(2, str, my_strlen(str));
        write(2, ": ", 2);
        write(2, strerror(errno), my_strlen(strerror(errno)));
        write(2, "\n", 1);
        exit(1);
    }
    return 0;
}

char *extract_filename(char **tab)
{
    int i = 0;
    char *str = NULL;

    for (i = 0; tab[i] != NULL; i++);
    str = my_strdup(tab[i - 1]);
    return str;
}

char *check_redirect(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++) {
        if (my_strcmp(tab[i], "<") == 0 || my_strcmp(tab[i], "<<") == 0 ||
        my_strcmp(tab[i], ">") == 0 || my_strcmp(tab[i], ">>") == 0)
            return tab[i];
    }
    return NULL;
}

char **extract_command(char **tab)
{
    int i = 0;
    int j = 0;
    char **tab1 = NULL;

    for (i = 0; tab[i] != NULL; i++) {
        if (my_strcmp(tab[i], "<") == 0 || my_strcmp(tab[i], "<<") == 0 ||
        my_strcmp(tab[i], ">") == 0 || my_strcmp(tab[i], ">>") == 0)
            break;
    }
    tab1 = malloc(sizeof(char *) * (i + 1));
    while (j < i) {
        tab1[j] = my_strdup(tab[j]);
        j++;
    }
    tab1[j] = NULL;
    return tab1;
}

static void cut_double_inf(int *fd, char *dest)
{
    pipe(fd);
    write(fd[1], dest, my_strlen(dest));
    dup2(fd[0], 0);
    close(fd[0]);
    dup2(1, fd[1]);
    close(fd[1]);
}

static int double_inf(char *str)
{
    int fd[2] = {0, 0};
    char *get = NULL;
    size_t n = 0;
    int i = 0;
    char *dest = "";
    char *command = malloc(sizeof(char) * (my_strlen(str) + 2));

    for (i = 0; str[i] != '\0'; i++)
        command[i] = str[i];
    command[i] = '\n';
    command[i + 1] = '\0';
    while (getline(&get, &n, stdin) != -1) {
        if (my_strcmp(get, command) == 0)
            break;
        dest = concat_string(get, dest, my_strlen(get) + my_strlen(dest));
    }
    free(command);
    cut_double_inf(fd, dest);
    free(dest);
    return 0;
}

int inf_redirect(char *file, char *str)
{
    int fd = 0;

    if (my_strcmp(str, "<") == 0) {
        fd = open(file, O_RDONLY);
        check_errno_value(file);
        dup2(fd, 0);
        close(fd);
    }
    if (my_strcmp(str, "<<") == 0)
        return double_inf(file);
    return 0;
}
