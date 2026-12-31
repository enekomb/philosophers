/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdio.h>

void	announce(t_philosopher *philosopher, char const *action)
{
	t_table	*table;

	table = philosopher->table;
	pthread_mutex_lock(&table->state);
	if (!table->is_dinner_over)
		printf("%ld %d %s\n", read_clock() - table->start,
			philosopher->number, action);
	pthread_mutex_unlock(&table->state);
}

/* With only one philosopher both forks are the same one: it cannot eat. */
static void	eat(t_philosopher *philosopher)
{
	t_table	*table;

	table = philosopher->table;
	pthread_mutex_lock(philosopher->first_fork);
	announce(philosopher, "has taken a fork");
	if (philosopher->first_fork == philosopher->second_fork)
		wait_for(table, (long)table->settings.time_to_die * 2);
	else
	{
		pthread_mutex_lock(philosopher->second_fork);
		announce(philosopher, "has taken a fork");
		pthread_mutex_lock(&table->state);
		philosopher->last_meal = read_clock() - table->start;
		pthread_mutex_unlock(&table->state);
		announce(philosopher, "is eating");
		wait_for(table, table->settings.time_to_eat);
		pthread_mutex_lock(&table->state);
		philosopher->meals++;
		pthread_mutex_unlock(&table->state);
		pthread_mutex_unlock(philosopher->second_fork);
	}
	pthread_mutex_unlock(philosopher->first_fork);
}

/* If they are an odd number, somebody always has to wait two turns. Whoever
** has just eaten thinks a little longer, so as not to jump the queue. */
static void	think(t_philosopher *philosopher)
{
	t_settings	*settings;
	long		courtesy;

	settings = &philosopher->table->settings;
	announce(philosopher, "is thinking");
	courtesy = 2L * settings->time_to_eat - settings->time_to_sleep;
	if (settings->philosophers % 2 == 1 && courtesy > 0)
		wait_for(philosopher->table, courtesy);
}

void	*live(void *argument)
{
	t_philosopher	*philosopher;
	t_table			*table;

	philosopher = argument;
	table = philosopher->table;
	pthread_mutex_lock(&table->state);
	pthread_mutex_unlock(&table->state);
	if (philosopher->number % 2 == 0)
		wait_for(table, table->settings.time_to_eat / 2);
	while (!is_dinner_over(table))
	{
		eat(philosopher);
		announce(philosopher, "is sleeping");
		wait_for(table, table->settings.time_to_sleep);
		think(philosopher);
	}
	return (NULL);
}
