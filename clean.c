/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:10 by emunoz            #+#    #+#             */
/*   Updated: 2024/06/20 12:38:14 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_destroy_forks(t_args *args, pthread_mutex_t *forks, int nbr_forks)
{
	int	i;

	i = 0;
	pthread_mutex_destroy(&args->print_mutex);
	pthread_mutex_destroy(&args->dead_mutex);
	pthread_mutex_destroy(&args->meal_mutex);
	while (i < nbr_forks)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
}

void	ft_clean(t_philo *philo, int flag)
{
	if (flag == 1)
		printf ("Error\n");
	free(philo->forks);
	free(philo);
}
