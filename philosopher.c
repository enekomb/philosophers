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

/*
** If they are an odd number, one is always left out. The time between two
** meals of the same philosopher that lets everybody eat is a bit more than two
** turns: whoever has just eaten waits for that, so as not to jump the queue.
*/
static long	measure_round(const t_settings *settings)
{
	const int	eating_at_once = settings->philosophers / 2;

	if (settings->philosophers % 2 == 0 || eating_at_once == 0)
		return (0);
	return ((long)settings->time_to_eat * settings->philosophers
		/ eating_at_once);
}

static void	think(t_philosopher *philosopher)
{
	const t_settings	*settings = &philosopher->table->settings;
	const long			courtesy = measure_round(settings)
		- settings->time_to_eat - settings->time_to_sleep;

	announce(philosopher, "is thinking");
	if (courtesy > 0)
		wait_for(philosopher->table, courtesy);
}

/* Nobody starts until the last one has sat down, and not all at once. */
static void	wait_for_turn(t_philosopher *philosopher)
{
	t_table		*table;
	int			philosophers;
	long		round;

	table = philosopher->table;
	philosophers = table->settings.philosophers;
	round = measure_round(&table->settings);
	pthread_mutex_lock(&table->state);
	pthread_mutex_unlock(&table->state);
	if (round > 0)
		wait_for(table, (long)(philosopher->number - 1) * (philosophers / 2)
			% philosophers * round / philosophers);
	else if (philosopher->number % 2 == 0)
		wait_for(table, table->settings.time_to_eat / 2);
}

void	*live(void *argument)
{
	t_philosopher	*philosopher;
	t_table			*table;

	philosopher = argument;
	table = philosopher->table;
	wait_for_turn(philosopher);
	while (!is_dinner_over(table))
	{
		eat(philosopher);
		announce(philosopher, "is sleeping");
		wait_for(table, table->settings.time_to_sleep);
		think(philosopher);
	}
	return (NULL);
}
