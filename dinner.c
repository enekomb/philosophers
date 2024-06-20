/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dinner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:25 by emunoz            #+#    #+#             */
/*   Updated: 2024/06/20 14:02:15 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	ft_eat(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	ft_print_status(philo, "has taken a fork");
	pthread_mutex_lock(philo->right_fork);
	ft_print_status(philo, "has taken a fork");
	philo->eating = 1;
	ft_print_status(philo, "is eating");
	pthread_mutex_lock(philo->meal_mutex);
	philo->last_meal = ft_timer();
	philo->meal_counter++;
	pthread_mutex_unlock(philo->meal_mutex);
	philo->eating = 0;
	ft_usleep(philo->time2eat);
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

static void	ft_sleep_think(t_philo *philo)
{
	ft_print_status(philo, "is sleeping");
	ft_usleep(philo->time2sleep);
	ft_print_status(philo, "is thinking");
}

void	ft_print_status(t_philo *philo, char *str)
{
	pthread_mutex_lock(philo->print_mutex);
	if (ft_is_alive(philo))
	{
		printf("%lu ", ft_timer() - philo->time2start);
		printf("%d %s\n", philo->id, str);
	}
	pthread_mutex_unlock(philo->print_mutex);
}

int	ft_is_alive(t_philo *philo)
{
	pthread_mutex_lock(philo->dead_mutex);
	if (!*philo->is_alive)
		return (pthread_mutex_unlock(philo->dead_mutex), 0);
	pthread_mutex_unlock(philo->dead_mutex);
	return (pthread_mutex_unlock(philo->dead_mutex), 1);
}

void	*ft_dinner(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		ft_usleep(1);
	while (ft_is_alive(philo))
	{
		if (philo->nbr_philos == 1)
		{
			pthread_mutex_lock(philo->left_fork);
			ft_print_status(philo, "has taken a fork");
			ft_usleep(philo->time2die);
			pthread_mutex_unlock(philo->left_fork);
			break ;
		}
		ft_eat(philo);
		ft_sleep_think(philo);
	}
	return (NULL);
}
