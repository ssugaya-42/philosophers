NAME	= philo

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
PTHREAD	= -pthread

SRCS	= main.c \
		  parse.c \
		  init.c \
		  cleanup.c \
		  state.c \
		  print.c \
		  time_utils.c \
		  start_threads.c \
		  philo_routine.c \
		  monitor_routine.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(PTHREAD) $(OBJS) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(CFLAGS) $(PTHREAD) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
