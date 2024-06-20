NAME		= philo
CC 			= gcc
CFLAGS 		= -Wall -Werror -Wextra -g3
RM 			= rm -f

PHILO			=	main.c		\
					dinner.c	\
					monitor.c	\
					clean.c		\
					utils.c		\

OBJS		= $(PHILO:%.c=%.o)

Y = "\033[33m"
R = "\033[31m"
G = "\033[32m"
B = "\033[34m"
X = "\033[0m"
UP = "\033[A"
CUT = "\033[K"

all:		$(NAME)

%.o: %.c
			@$(CC) -g $(CFLAGS) -c $< -o $@ -I./
			@printf $(UP)$(CUT)
			@echo $(Y)Compiling [$<]...$(X)

$(NAME): 	$(OBJS)
			@$(CC) -o $(NAME) $(OBJS) -pthread
			@printf $(UP)$(CUT)		
			@echo $(Y)Compiling [$(NAME)]...$(X)
			@echo $(G)Finished [$(NAME)]$(X)


clean:
			@$(RM) $(OBJS)
			@echo $(R)Removed [$(OBJS)]$(X)

fclean:		clean
			@$(RM) $(OBJS)
			@$(RM) $(NAME)
			@echo $(R)Removed [$(NAME)]$(X)

re:			fclean all

.PHONY:		all clean fclean re