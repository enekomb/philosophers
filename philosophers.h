/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 12:38:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/31 18:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
# define PHILOSOPHERS_H

# include <pthread.h>

# define MAX_PHILOSOPHERS 200
# define NO_LIMIT -1

/* All the times are in milliseconds. */
typedef struct s_settings
{
	int	philosophers;
	int	time_to_die;
	int	time_to_eat;
	int	time_to_sleep;
	int	meals;
}	t_settings;

typedef struct s_philosopher
{
	int				number;
	int				meals;
	long			last_meal;
	pthread_t		thread;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	struct s_table	*table;
}	t_philosopher;

/* The state protects the meals of everybody and whether the dinner goes on.
** What is written holds it too, so that nothing appears after a death. */
typedef struct s_table
{
	t_settings		settings;
	long			start;
	int				is_dinner_over;
	pthread_mutex_t	state;
	pthread_mutex_t	forks[MAX_PHILOSOPHERS];
	t_philosopher	philosophers[MAX_PHILOSOPHERS];
}	t_table;

int		read_settings(t_settings *settings, int argc, char **argv);

int		prepare_table(t_table *table);
int		serve_dinner(t_table *table);
void	clear_table(t_table *table, int forks);

void	*live(void *argument);
void	announce(t_philosopher *philosopher, char const *action);

void	watch(t_table *table);
int		is_dinner_over(t_table *table);

long	read_clock(void);
void	wait_for(t_table *table, long milliseconds);

#endif
