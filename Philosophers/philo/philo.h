/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdalloli <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:01:59 by mdalloli          #+#    #+#             */
/*   Updated: 2025/03/25 14:02:03 by mdalloli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>
# include <limits.h>
# include <unistd.h>

typedef struct s_table
{
	long			num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			nbr_limit_meals;
	long			start_simulation;
	long			end_simulation;
	pthread_mutex_t	*print_mutex;
	pthread_mutex_t	*simulation_mutex;			
}	t_table;

typedef struct s_philo
{
	long			id;
	long			meals_eaten;
	long			last_meal;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	pthread_t		thread_id;
	t_table			*table;
}	t_philo;

// init.c
void	init_data(t_table *table);
void	init_thread(t_table *table, t_philo **philos);

// utils.c
void	exit_error(const char *err);
void	print_message(t_philo *philo, char *message, long start, int id);
long	get_time(void);
void	free_philos(t_philo **philos);
int		is_philo_dead(t_philo *philos);
int		all_philos_full(t_philo *philo);

// routine.c 
int		philo_thinks(t_philo *philo);
int		philo_sleeps(t_philo *philo);
int		philo_eats(t_philo *philo);
int		one_philo(t_philo *philo);
void	*philo_routine(void *arg);

// parsing.c
int		parse_input(t_table *table, char **argv);
long	ft_atol(const char *str);

#endif