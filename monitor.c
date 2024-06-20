/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:42 by emunoz            #+#    #+#             */
/*   Updated: 2024/06/20 14:00:08 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_finish(t_philo *philos, int finished_eating)
{
	if (finished_eating == philos[0].nbr_philos)
	{
		pthread_mutex_lock(philos[0].dead_mutex);
		*philos->is_alive = 0;
		return (pthread_mutex_unlock(philos[0].dead_mutex), 1);
	}
	return (0);
}

static int	ft_dead(t_philo *philos)
{
	int	i;
	int	finished_eating;

	i = 0;
	finished_eating = 0;
	while (i < philos[0].nbr_philos)
	{
		if (philos[0].nbr_meals != -1)
		{
			pthread_mutex_lock(philos[i].meal_mutex);
			if (philos[i].meal_counter >= philos[0].nbr_meals)
				finished_eating++;
			pthread_mutex_unlock(philos[i].meal_mutex);
		}
		if (ft_timer() - philos[i].last_meal >= philos->time2die)
		{
			ft_print_status(&philos[i], "died");
			pthread_mutex_lock(philos[0].dead_mutex);
			*philos->is_alive = 0;
			return (pthread_mutex_unlock(philos[0].dead_mutex), 1);
		}
		i++;
	}
	return (ft_finish(philos, finished_eating));
}

void	*ft_monitor(void *arg)
{
	t_philo	*philos;

	philos = (t_philo *)arg;
	while (1)
	{
		if (ft_dead(philos) == 1)
			break ;
	}
	return (NULL);
}
