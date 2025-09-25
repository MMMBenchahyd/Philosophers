NAME	= philo 
SRCS	= philo_init.c main.c philosopher.c func_help.c func_help2.c monitor.c

CC		= cc
FLAGS	= -Wall -Wextra -Werror
RM		= rm -f

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -o $(NAME)

%.o: %.c philo.h
	$(CC) $(FLAGS) -c $< -o $@

re: fclean all

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)