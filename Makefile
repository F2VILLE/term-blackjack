CC = cc 
CF = -Wall -Wextra -Werror -O2

NAME = blackjack
SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)
INCS = -I includes/

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CF) $(INCS) -o $@ $^
	
%.o: %.c
	$(CC) $(CF) $(INCS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

run: re
	./$(NAME)

.PHONY: all clean fclean re run