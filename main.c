/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdio.h>

#define USAGE "Usage: ./philo philosophers time_to_die time_to_eat \
time_to_sleep [meals]\n\
Times in milliseconds. Whole numbers above 0, and up to %d philosophers.\n"

int	main(int argc, char **argv)
{
	static t_table	table;

	if (!read_settings(&table.settings, argc, argv))
	{
		fprintf(stderr, USAGE, MAX_PHILOSOPHERS);
		return (1);
	}
	if (!prepare_table(&table) || !serve_dinner(&table))
	{
		fprintf(stderr, "The system does not allow so many threads.\n");
		return (1);
	}
	return (0);
}
