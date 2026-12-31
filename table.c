/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   table.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"

void	clear_table(t_table *table, int forks)
{
	while (forks-- > 0)
		pthread_mutex_destroy(&table->forks[forks]);
	pthread_mutex_destroy(&table->state);
}

/* The even ones take their forks the other way round. If everybody took the
** left one first, all could end up with one fork, waiting for ever. */
static void	seat_philosopher(t_table *table, int seat)
{
	t_philosopher	*philosopher;
	pthread_mutex_t	*left;
	pthread_mutex_t	*right;

	philosopher = &table->philosophers[seat];
	left = &table->forks[seat];
	right = &table->forks[(seat + 1) % table->settings.philosophers];
	philosopher->number = seat + 1;
	philosopher->table = table;
	philosopher->first_fork = left;
	philosopher->second_fork = right;
	if (philosopher->number % 2 == 0)
	{
		philosopher->first_fork = right;
		philosopher->second_fork = left;
	}
}

int	prepare_table(t_table *table)
{
	int	seat;

	if (pthread_mutex_init(&table->state, NULL) != 0)
		return (0);
	seat = 0;
	while (seat < table->settings.philosophers)
	{
		if (pthread_mutex_init(&table->forks[seat], NULL) != 0)
			return (clear_table(table, seat), 0);
		seat_philosopher(table, seat);
		seat++;
	}
	return (1);
}

/* Nobody starts until all are seated, because they need the state to begin. */
static int	seat_everybody(t_table *table)
{
	int	seated;

	seated = 0;
	pthread_mutex_lock(&table->state);
	while (seated < table->settings.philosophers
		&& pthread_create(&table->philosophers[seated].thread, NULL,
			live, &table->philosophers[seated]) == 0)
		seated++;
	table->is_dinner_over = seated < table->settings.philosophers;
	table->start = read_clock();
	pthread_mutex_unlock(&table->state);
	return (seated);
}

int	serve_dinner(t_table *table)
{
	int	seated;
	int	i;

	seated = seat_everybody(table);
	watch(table);
	i = 0;
	while (i < seated)
		pthread_join(table->philosophers[i++].thread, NULL);
	clear_table(table, table->settings.philosophers);
	return (seated == table->settings.philosophers);
}
