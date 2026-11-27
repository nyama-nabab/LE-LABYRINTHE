NAME = labyrinthe
CC = gcc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
all: $(NAME)
$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)
%.o: %.c labyrinthe.h
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	$(RM) $(OBJS)
fclean: clean
	$(RM) $(NAME)
re: fclean clean
.PHONY: all clean fclean re
