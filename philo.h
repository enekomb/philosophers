/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:52 by emunoz            #+#    #+#             */
/*   Updated: 2024/06/20 12:40:11 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <string.h>
# include <stdint.h>
# include <stdbool.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo
{
	int				id;
	int				eating;
	int				meal_counter;
	int				nbr_philos;
	int				nbr_meals;
	int				*is_alive;
	size_t			last_meal;
	size_t			time2die;
	size_t			time2eat;
	size_t			time2sleep;
	size_t			time2start;
	pthread_t		thread;
	pthread_mutex_t	*forks;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	*print_mutex;
	pthread_mutex_t	*meal_mutex;
	pthread_mutex_t	*dead_mutex;
}	t_philo;

typedef struct s_args
{
	int				alive;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	dead_mutex;
	t_philo			*philos;
}	t_args;

//UTILS
int		ft_isnum(const char *str);
int		ft_atoi(const char *str);
int		ft_usleep(size_t milliseconds);
size_t	ft_timer(void);
void	ft_print_status(t_philo *philo, char *str);

//INIT
int		ft_init_args(t_philo *philo, char *argv[]);
int		ft_init_philos(t_philo *philos, t_philo *aux, t_args *arg);
int		ft_init_threads(t_args *args, pthread_mutex_t *forks);

//DINNER
int		is_alive(t_philo *philo);
void	ft_eat(t_philo *philo);
void	ft_sleep_think(t_philo *philo);
void	*ft_dinner(void *arg);

//MONITOR
void	*ft_monitor(void *arg);

//CLEAN
void	ft_destroy_forks(t_args *args, pthread_mutex_t *forks, int nbr_forks);
void	ft_clean(t_philo *philo, int flag);

#endif