/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:35 by emunoz            #+#    #+#             */
/*   Updated: 2024/06/20 12:38:38 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_init_args(t_philo *aux, char *argv[])
{
	if (!ft_isnum(argv[1]) || !ft_isnum(argv[2])
		|| !ft_isnum(argv[3]) || !ft_isnum(argv[4]))
		return (-1);
	aux->nbr_philos = ft_atoi(argv[1]);
	if (aux->nbr_philos <= 0 || aux->nbr_philos > 200)
		return (-1);
	aux->time2die = ft_atoi(argv[2]);
	if (aux->time2die <= 0)
		return (-1);
	aux->time2eat = ft_atoi(argv[3]);
	if (aux->time2eat <= 0)
		return (-1);
	aux->time2sleep = ft_atoi(argv[4]);
	if (aux->time2sleep <= 0)
		return (-1);
	if (argv[5] != NULL)
	{
		if (ft_isnum(argv[5]) && ft_atoi(argv[5]) > 0)
			aux->nbr_meals = ft_atoi(argv[5]);
	}
	else
		aux->nbr_meals = -1;
	return (0);
}

int	ft_init_mutex(t_philo *philos, t_args *args)
{
	args->alive = 1;
	args->philos = philos;
	if (pthread_mutex_init(&args->print_mutex, NULL) != 0)
		return (printf("Error\n"), -1);
	if (pthread_mutex_init(&args->dead_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&args->print_mutex);
		return (printf("Error\n"), -1);
	}
	if (pthread_mutex_init(&args->meal_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&args->print_mutex);
		pthread_mutex_destroy(&args->dead_mutex);
		return (printf("Error\n"), -1);
	}
	return (0);
}

int	ft_init_philos(t_philo *philos, t_philo *aux, t_args *args)
{
	int	i;

	i = -1;
	while (++i < aux->nbr_philos)
	{
		if (pthread_mutex_init(&philos->forks[i], NULL) != 0)
			return (ft_destroy_forks(args, philos->forks, i -1), -1);
		philos[i].id = i + 1;
		philos[i].eating = 0;
		philos[i].meal_counter = 0;
		philos[i].nbr_philos = aux->nbr_philos;
		philos[i].nbr_meals = aux->nbr_meals;
		philos[i].time2die = aux->time2die;
		philos[i].time2eat = aux->time2eat;
		philos[i].time2sleep = aux->time2sleep;
		philos[i].time2start = ft_timer();
		philos[i].last_meal = ft_timer();
		philos[i].is_alive = &args->alive;
		philos[i].print_mutex = &args->print_mutex;
		philos[i].meal_mutex = &args->meal_mutex;
		philos[i].dead_mutex = &args->dead_mutex;
		philos[i].left_fork = &philos->forks[i];
		philos[i].right_fork = &philos->forks[(i + 1) % aux->nbr_philos];
	}
	return (0);
}

int	ft_init_threads(t_args *args, pthread_mutex_t *forks)
{
	pthread_t	monitor_thread;
	int			i;
	int			nbr_forks;

	nbr_forks = args->philos[0].nbr_philos;
	if (pthread_create(&monitor_thread, NULL, ft_monitor, args->philos) != 0)
		return (ft_destroy_forks(args, forks, nbr_forks), -1);
	i = -1;
	while (++i < args->philos[0].nbr_philos)
		if (pthread_create(&args->philos[i].thread, NULL,
				ft_dinner, &args->philos[i]) != 0)
			return (ft_destroy_forks(args, forks, nbr_forks), -1);
	i = -1;
	while (++i < args->philos[0].nbr_philos)
		if (pthread_join(args->philos[i].thread, NULL) != 0)
			return (ft_destroy_forks(args, forks, nbr_forks), -1);
	if (pthread_join(monitor_thread, NULL) != 0)
		return (ft_destroy_forks(args, forks, nbr_forks), -1);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_philo			*philos;
	t_philo			aux;
	t_args			args;

	if (argc < 5 || argc > 6 || ft_init_args(&aux, argv) == -1)
		return (printf("Error\n"), 1);
	philos = malloc(sizeof(t_philo) * aux.nbr_philos);
	if (!philos)
		return (printf("Error\n"), 1);
	philos->forks = malloc(sizeof(pthread_mutex_t) * aux.nbr_philos);
	if (!philos->forks)
		return (printf("Error\n"), 1);
	if (ft_init_mutex(philos, &args) == -1)
		return (ft_clean(philos, 0), 1);
	if (ft_init_philos(philos, &aux, &args) == -1)
		return (ft_clean(philos, 1), 1);
	if (ft_init_threads(&args, philos->forks) == -1)
		return (ft_clean(philos, 1), 1);
	ft_destroy_forks(&args, philos->forks, aux.nbr_philos);
	ft_clean(philos, 0);
	return (0);
}
