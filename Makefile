##
## EPITECH PROJECT, 2024
## minishell1
## File description:
## makefile
##

SRC	=	./src/parsing.c\
		./src/parsing1.c\
		./src/parsing2.c\
		./src/find_command.c\
		./src/my_functions.c\
		./src/execute.c\
		./src/builtins.c\
		./src/builtins1.c\
		./src/setenv.c\
		./src/unsetenv.c\
		./src/str_to_word_array.c\
		./src/error.c\
		./src/for_cut.c\
		./src/split_commands.c\
		./src/str_to_word_array1.c\
		./src/pipe_functions.c\
		./src/pipe_functions1.c\
		./src/redirections.c\
		./src/main.c\
		./src/pipe_tab_functions.c\
		./src/history_function.c\
		./src/history_data.c\
		./src/history.c\
		./src/gettime.c\
		./src/handle_history.c\
		./src/and_separator.c\
		./src/or_separator.c\
		./src/globbings.c\
		./src/ctrl_functions.c\
		./src/deactivate_chars.c\
		./src/line_edition.c\
		./src/rebinding_functions.c\
		./src/clean.c\
		./src/up_down.c\
		./src/globe.c\
		./src/clean_str.c\
		./src/inhibitors.c\
		./src/where_which.c	\
		./src/alias.c	\
		./src/tab_modifier.c\
		./src/local_variables.c\
		./src/unset_variables.c\
		./src/handle_local_variables.c\
		./src/list_to_tab.c	\
		./src/sorted_params.c\
		./src/repeat.c\
		./src/handle_sig.c	\
		./src/priority.c\
		./src/my_strstr.c\
		./src/jobs.c	\
		./src/magics.c
all	:
	gcc -g -g3 $(SRC) -o 42sh

clean	:
	rm -f ./src/*~
	rm -f ./include/*~
	rm -f ./src/*#
	rm -f *vgcore*

fclean	:clean
	rm -f 42sh

re	:fclean all

style	:fclean
		coding-style . .
		clear
		cat coding-style-reports.log
		rm -f coding-style-reports.log
