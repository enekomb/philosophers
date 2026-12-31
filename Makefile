# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: emunoz <emunoz@student.42.fr>                +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 2024/06/20 12:00:00 by emunoz              #+#    #+#             #
#   Updated: 2026/12/31 18:00:00 by emunoz             ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME		= philo
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
BUILD		= build
SOURCES		= clock.c main.c monitor.c philosopher.c read_settings.c table.c
OBJECTS		= $(SOURCES:%.c=$(BUILD)/%.o)

all: $(NAME)

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/%.o: %.c philosophers.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(NAME)
	python3 test/test_philosophers.py

clean:
	rm -rf $(BUILD)

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all test clean fclean re
