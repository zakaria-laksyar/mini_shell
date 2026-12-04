NAME = minishell
COMPILER = cc
CFLAGS = -Wall -Wextra -Werror -fsanitize=address -g
RM = rm -f

SRCS = main.c \
	parsing/list.c parsing/open_files.c helpers/ft_itoa.c \
	parsing/cmd_list.c parsing/parsing_utils.c parsing/create_execute_struct.c \
	parsing/tokenazation_utils.c parsing/tokenazation.c parsing/open_heredoc.c parsing/expanding.c \
	parsing/expand_qouting_word.c parsing/expand_word.c parsing/signals.c parsing/parsing.c \
	parsing/remove_qoute.c parsing/set_environment.c parsing/free_list.c parsing/utils.c \
	execution/execute.c execution/builtins.c execution/helpers1.c execution/helpers2.c \
	execution/helpers3.c execution/run_command.c execution/builtins/export.c \
	execution/builtins/cd.c execution/builtins/pwd.c execution/builtins/echo.c \
	execution/builtins/exit.c parsing/expanding_utils.c \
	helpers/cleanup.c helpers/put_utils.c helpers/env.c helpers/errors.c \
	helpers/str_utils1.c helpers/str_utils2.c helpers/str_utils3.c helpers/str_utils4.c helpers/str_utils5.c \


OBJS = $(SRCS:.c=.o)

all: ${NAME}

${NAME}: ${OBJS} minishell.h 
	${COMPILER} ${CFLAGS} ${OBJS} -o ${NAME} -lreadline

%.o: %.c minishell.h
	$(COMPILER) $(CFLAGS) -c $< -o $@

clean:
	${RM} ${OBJS}

fclean: clean
	${RM} ${NAME}

re: fclean all
