/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_settings.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <limits.h>

/* Answers 0 if it is not a whole number between 1 and the largest int. */
static int	read_positive_number(char const *text)
{
	long	number;

	number = 0;
	while (*text >= '0' && *text <= '9' && number <= INT_MAX)
		number = number * 10 + (*text++ - '0');
	if (*text || number > INT_MAX)
		return (0);
	return (number);
}

int	read_settings(t_settings *settings, int argc, char **argv)
{
	if (argc < 5 || argc > 6)
		return (0);
	settings->philosophers = read_positive_number(argv[1]);
	settings->time_to_die = read_positive_number(argv[2]);
	settings->time_to_eat = read_positive_number(argv[3]);
	settings->time_to_sleep = read_positive_number(argv[4]);
	settings->meals = NO_LIMIT;
	if (argc == 6)
		settings->meals = read_positive_number(argv[5]);
	return (settings->philosophers && settings->time_to_die
		&& settings->time_to_eat && settings->time_to_sleep
		&& settings->meals && settings->philosophers <= MAX_PHILOSOPHERS);
}
