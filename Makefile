NAME = mini_shell

SRCS =  ft_split.c list.c ft_strdup.c ft_strjoin.c get_next_line.c create_execute_struct.c tokenazation.c open_heredoc.c expanding.c expand_qouting_word.c expand_word.c remove_qoute.c main.c 
OBJS = $(SRCS:.c=.o)

CC = cc
FLAGS = -Wall -Wextra -Werror -fsanitize=address -g


all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS) -lreadline

%.o: %.c mini_shell.h
	$(CC) $(FLAGS) -c $< -o $@


clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME)

re: fclean all

git:
	git add .
	git commit -m "mini_shell"
	git push