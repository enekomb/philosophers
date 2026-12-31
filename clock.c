/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clock.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <sys/time.h>
#include <unistd.h>

#define LONG_PAUSE_MICROSECONDS 1000
#define SHORT_PAUSE_MICROSECONDS 100

long	read_clock(void)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return (now.tv_sec * 1000L + now.tv_usec / 1000);
}

/* One long usleep() wakes up late, and would go on after the dinner is over.
** Near the end the pauses are shorter, to be on time. */
void	wait_for(t_table *table, long milliseconds)
{
	long	end;
	long	left;

	end = read_clock() + milliseconds;
	left = milliseconds;
	while (left > 0 && !is_dinner_over(table))
	{
		if (left > 2)
			usleep(LONG_PAUSE_MICROSECONDS);
		else
			usleep(SHORT_PAUSE_MICROSECONDS);
		left = end - read_clock();
	}
}
