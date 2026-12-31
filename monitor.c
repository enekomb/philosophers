/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdio.h>
#include <unistd.h>

#define PAUSE_MICROSECONDS 1000

int	is_dinner_over(t_table *table)
{
	int	is_over;

	pthread_mutex_lock(&table->state);
	is_over = table->is_dinner_over;
	pthread_mutex_unlock(&table->state);
	return (is_over);
}

/* The state has to be held to look at this. */
static int	has_starved(t_table *table, t_philosopher *philosopher, long now)
{
	return (now - philosopher->last_meal >= table->settings.time_to_die);
}

static void	check_everybody(t_table *table)
{
	t_philosopher	*philosopher;
	long			now;
	int				seat;
	int				satisfied;

	now = read_clock() - table->start;
	seat = 0;
	satisfied = 0;
	while (seat < table->settings.philosophers && !table->is_dinner_over)
	{
		philosopher = &table->philosophers[seat++];
		if (has_starved(table, philosopher, now))
		{
			printf("%ld %d died\n", now, philosopher->number);
			table->is_dinner_over = 1;
		}
		satisfied += table->settings.meals != NO_LIMIT
			&& philosopher->meals >= table->settings.meals;
	}
	if (satisfied == table->settings.philosophers)
		table->is_dinner_over = 1;
}

void	watch(t_table *table)
{
	while (!is_dinner_over(table))
	{
		pthread_mutex_lock(&table->state);
		check_everybody(table);
		pthread_mutex_unlock(&table->state);
		usleep(PAUSE_MICROSECONDS);
	}
}
