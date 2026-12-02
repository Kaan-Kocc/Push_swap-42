NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I.

SRCS		= main.c \
			  arg.c \
			  pars.c \
			  order.c \
			  simple.c \
			  medium.c \
			  complex.c \
			  push_swap_utils.c \
			  ft_split.c \
			  normalize.c \
			  strategy.c \
			  bench.c \
			  moves/moves_utils.c \
			  moves/pushes.c \
			  moves/swaps.c \
			  moves/rotates.c \
			  moves/reverse_rotates.c

OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
