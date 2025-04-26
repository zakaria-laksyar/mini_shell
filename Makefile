NAME = mini_shell

SRCS = main.c ft_split.c list.c ft_strdup.c
OBJS = $(SRCS:.c=.o)

CC = cc
FLAGS = -Wall -Wextra -Werror -fsanitize=address -g

LIBFT_DIR = libft
# LIBFT = $(LIBFT_DIR)/libft.a

READLINE_FLAGS = -lreadline

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS) -L$(LIBFT_DIR) -lft $(READLINE_FLAGS)

%.o: %.c mini_shell.h
	$(CC) $(FLAGS) -c $< -o $@

# $(LIBFT):
# 	make -C $(LIBFT_DIR)

clean:
	rm -rf $(OBJS)
# make -C $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(NAME)
# make -C $(LIBFT_DIR) fclean

re: fclean all

git:
	git add .
	git commit -m "mini_shell"
	git push