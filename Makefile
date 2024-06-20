NAME		= philo

CC 			= cc
CFLAGS 		= -Wall -Werror -Wextra -g
RM 			= rm -f

PHILO			=	main.c		\
					dinner.c	\
					monitor.c	\
					clean.c		\
					utils.c		\

OBJS		= $(PHILO:%.c=%.o)

%.o: %.c
	@$(CC) -g $(CFLAGS) -c $< -o $@ -I./

all:		$(NAME)

$(NAME): 	$(OBJS)
		 	@$(CC) -o $(NAME) $(OBJS) -pthread

clean:
			$(RM) $(OBJS)
			@echo "Objects removed"

fclean:		clean
			$(RM) $(NAME)
			@echo "PHILO removed"

re:			fclean all

.PHONY:		all clean fclean re