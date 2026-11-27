NAME    = taskman
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror

SRCS    = main.c ft_parse_int.c ft_list_init.c ft_task_add.c \
    ft_task_done.c ft_task_delete.c ft_task_list.c ft_list_free.c
OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c taskman.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
