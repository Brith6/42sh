/*
** EPITECH PROJECT, 2024
** my.h
** File description:
** my.h
*/
#include <stddef.h>
    #include <time.h>
    #include <stdbool.h>
    #include <errno.h>
    #include <stdarg.h>
    #include <stddef.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <string.h>
    #include <stdio.h>
    #include <sys/stat.h>
    #include <dirent.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <stddef.h>
    #include <stdio.h>
    #include <fcntl.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <signal.h>
    #include <termios.h>
    #include "struct.h"
    #include <glob.h>


#ifndef __MY_H__
    #define __MY_H__
    #define COND(src, d) (src[d.j] != '=' && src[d.j] != '\0')
    #define TWO(src, d, b, c) (src[d.j] != c && src[d.j] != b)
    #define BUFFER_SIZE 1024
    #define BUFFER_SIZE 1024
    #define SUSPENDED 0
    #define CONTINUED 1
    #define JOBS_NBR 1024

typedef struct my_list list_t;
struct my_list {
    char *key;
    char *value;
    list_t *next;
};

typedef struct clean val_t;
struct clean {
    int i;
    int j;
    int s;
};

typedef struct compteurs value_t;
struct compteurs {
    int j;
    int k;
    int n;
};

/*--------------------------Julci's functions--------------------------------*/
extern int cursor_pos;
extern history_t *history;
extern request_t *up_down;
extern char buffer[BUFFER_SIZE];
extern process_t jobs[JOBS_NBR];
extern int jobs_id;
extern int is_suspended;
extern int is_background;

int init_buffer(void);
int sig_handler(void);
char *returntime(void);
request_t *up_key(void);
request_t *down_key(void);
int left(int *cursor_pos);
int deactivate_chars(void);
int ctrl_a(int *cursor_pos);
char *handle_history(char *s);
int sweep_buffer(char buffer[]);
history_t *initialise_history(void);
int display_history(history_t *list);
int delete_history(history_t **list);
int right(int *cursor_pos, int *index);
int ctrl_e(int *cursor_pos, int *index);
int print_char(int i, int j, char *buffer);
int append_to_history(history_t **list, char *data);
int ctrl_k(int *index, int *cursor_pos, char buffer[]);
int ctrl_y(int *index, int *cursor_pos, char buffer[]);
int ctrl_w(int *index, int *cursor_pos, char buffer[]);
int condition_history(history_t **list, request_t **now);
int delete_request(history_t **list, int ref, char *data);
int copy_key_value_into_buffer(char buffer[], char *value);
int put_key_up(int *cursor_pos, int *index, char buffer[]);
int put_key_down(int *cursor_pos, int *index, char buffer[]);
char *search_in_history(history_t **list, int id, char *data);
char *replace_to_history(history_t **list, int id, char *data);
int redirection_key(int *cursor_pos, int *index, char buffer[]);
int return_line_command(char buffer[], int *index, int *cursor_pos);
int take_line(char buffer[], int *cursor_pos, int *index, char key);
int backspace(char buffer[], int *cursor_pos, int *index, char key);
int line_edition(char buffer[], int *cursor_pos, int *index, char key);
int ctrl_functions(char buffer[], int *cursor_pos, int *index, char key);
int append_into_buffer(int *index, int *cursor_pos, char buffer[], char key);


/*--------------------------Maite's functions--------------------------------*/
extern list_t **list;
extern list_t **local;
extern int check;
extern pid_t *pid;
extern int k;
extern int echo;
extern char **sv;
extern int j;
extern int **pipe_tab;
extern int p;
extern int s_and;
extern int s_or;
extern int max;
extern int f_or;
extern int s_and;
extern int repeat;
extern int f_and;
int or_priority(char **tab, char **path, char **env);
char *search(char *str);
int echo_local(char **tab);
int set_variable(char **tab, list_t **local);
int echo_local(char **tab);
int sort_local_variables(void);
int unset_variable(char **tab, list_t **local);
int local_settings(char **tab);
int local_variables_commands(char **tab);
int where_which_command(char **tab, char **env, char **path);
int repeat_command(char **tab, char **env, char **path, char *str);
char **globbing_table(char **tab);
int options_in_split(int echo, char *st, char **path, char **env);
int return_in_split(char **tab1, char *str, char **path, char **env);
int find_or(char *str);
int handle_separator_or(int echo, char **tab, char **path, char **env);
int check_pipe(char **tab1, char *str, char **path, char **env);
int find_pipe(char *str);
int split(int echo, char **tab, char **path, char **env);
int find_and(char *str);
void free_pipe_tab(void);
int **init(int **pipe_tab, int k);
int handle_pipe_syntax_error(char **tab1);
int check_errno_value(char *str);
char **extract_command(char **tab);
char *extract_filename(char **tab);
int check_space(char *str);
void cut(char **tab, char **env);
int inf_redirect(char *file, char *str);
int cut_redirect(char *command, char **tab, char **env, char *str);
int redirect1(char *command, char **tab, char **env, char *str);
char *concat_string(char *dest, char *src, int n);
int redirect(char *command, char **tab, char **env, char *str);
int handle_exec_error(char *command);
int execute_first(char *command, char **tab, char **env, char *str);
int execute_mid(char *command, char **tab, char **env, char *str);
int execute_last(char *command, char **tab, char **env, char *str);
int dir_cond(char **tab);
char *check_redirect(char **tab);
int wait_process(void);
char **my_str_to_word_array1(char *src, char c, char b);
int set_env(char **tab, char **env, list_t **list);
int unset_env(char **tab, char **env, list_t **list);
void output(int status);
int split1(char **env, char **tab, char **path);
int my_getline1(char **env, char **tab, char **path, char *str);
void replace_tab_space_by_semicolon(char *src, char c);
int split_command_line(char **path, char **env);
int file_dir(char *path);
void replace_tabulations_by_space(char *src);
int find_slash(char *str);
int for_errno(void);
void replace_tabulations_by_space(char *src);
int is_binary(char *str);
int for_cut(char **tab, int echo);
int disp_echo(int echo);
int for_exit(char **tab, int echo);
void my_put_nbr(long long int nb);
int simple_exec(char *command, char **tab, char **env, char *str);
int invalid_key(char *str);
char *cleanspace(char *str);
char **my_str_to_word_array(char *src, char c);
char *my_str_is_value(char *src);
char *my_strndup(char *src);
void free_list(list_t **list);
int is_dir(char *path);
list_t **del_back(list_t **list, char *str1, char *str2);
int first_push_back(list_t **list, char *str);
int len(char **tab);
char **get_tab(list_t **list);
char **my_setenv(char **env, char **tab, list_t **list);
char **my_unsetenv(char **env, char **tab, list_t **list);
list_t **push_back(list_t **list, char *str1, char *str2);
int execute_command(char *command, char **tab, char **env, char *str);
int command_options(char **tab, char **env, char **path, char *st);
int disp_env(char **env);
int basic_cd(char *str, char **env);
int change_root_dir(char **env);
int change_prev_dir(char **env);
int change_dir(char **tab, char **env);
int execute_cd(char **tab, char **env);
char *clean(char *str);
int clean_loop(char *src, int i);
int clean_len(char *src);
value_t len_loop(char *src, value_t d);
int my_strncmp(char *str1, char *str2, int m);
char *my_strdup(char *src);
int execute(char *command, char **tab, char **env, char *str);
char *remove_end(char *str);
int my_strlen(char *str);
int my_strcmp(char *str1, char *str2);
int my_getline(char **env, char **tab, char **path, char *str);
char **find_path(char **env);
char *find_command(char *str, char **env, char **path);
int first_line(char *str);
int *nbr_col(char *str);
int for_space(char *src, int j);
char **my_str_to_line_array(char *src);
char *my_strcat(char *str, char *src);
void free_tab(char **tab);
char **split_words(char *str);
char **change_env(char **env, char *str, char *old);
int find_and(char *str);
char *my_strstr(char *str, char *to_find);
/*----------------------------Tobi Fonction's------------------------*/
typedef struct alias {
    char *cmd;
    char *aliases;
    int check;
    struct alias *next;
}alias_t;
extern alias_t *alias;
extern int ver;
extern char **cmd;
extern int par;
extern int cmpt;
extern int if_alias;
extern int al_one;
alias_t *add_to_alias(alias_t **list, char *str, char *aliases);
int delete_in_list_d(alias_t **begin, char *ref);
int aliases_path(char **cmd);
int unalias_path(char **cmd);
int alias_without_params(void);
int without_globbings(char **the_path);
int number_of_dot(char **the_path_composite, char *pwd);
int total_number(char *pwd);
int check_if_globbing(char *cmd);
char **new_exec_table(char **old, char **news);
int check_if_globbing(char *cmd);
char **table_without(char **instruction);
glob_t globbings(char **tab, int off);
char **tok_word(char *str, char *sep, char c);
char **tab_modifier(char **tab, int size);
void sorted_list(alias_t **av, int ac);
// int len(char *const *tab);
/*--------------------------Bryann functions--------------------------------*/
char *cleaner(char *str);
char *extract(char *c_str, char c1, char c2);
int count_words(char **tab);
int count_c(char *src, char c);
int find_char(int i, char **tab);
char *process_quotes(char *src, int *c, int *i, int *k);
char **split_str(char *src, char c, char b);
char *process_magic(char *src, int *c, int *i, int *k);
char **my_magic_array(char *src, char c, char b);
#endif
