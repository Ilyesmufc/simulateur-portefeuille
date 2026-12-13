NAME	= portefeuille
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -O2
SRCS	= src/main.c src/market.c src/portfolio.c src/stats.c src/save.c src/rng.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
