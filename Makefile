CC = cc
CFLAGS = -Wall -Werror -Wextra -g
NAME = minishell
M_SRC = pipex.c pipex_close.c pipex_free.c pipex_process.c pipex_utils.c
M_OBJ = $(M_SRC:.c=.o)

LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_DIR = ./libft

all : $(NAME)

$(NAME): $(M_OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(M_OBJ) -o $(NAME) $(LIBFT) -lreadline

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT) :
	make -C $(LIBFT_DIR)

clean :
	rm -f $(M_OBJ)
	make -C $(LIBFT_DIR) clean

fclean : clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re : fclean all

.PHONY : all clean fclean re
