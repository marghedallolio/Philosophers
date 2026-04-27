/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdalloli <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:12:46 by mdalloli          #+#    #+#             */
/*   Updated: 2025/03/25 14:12:47 by mdalloli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Inizializza e avvia i thread per ogni filosofo, poi li unisce
Imposta il tempo di inizio simulazione e i mutex globali
Libera la memoria dei filosofi e dei thread alla fine della simulazione */
void	init_thread(t_table *table, t_philo **philos)
{
	pthread_t	*thread;
	int			i;

	i = -1;
	pthread_mutex_init(table->print_mutex, NULL),
	pthread_mutex_init(table->simulation_mutex, NULL);
	thread = malloc(sizeof(pthread_t) * table->num_philos);
	table->end_simulation = 0;
	table->start_simulation = get_time();
	while (++i < table->num_philos)
		pthread_create(&thread[i], NULL, philo_routine, philos[i]);
	i = -1;
	while (++i < table->num_philos)
		pthread_join(thread[i], NULL);
	free_philos(philos);
	free(thread);
}

/* Alloca e inizializza i dati necessari per ogni filosofo
Collega le forchette in modo circolare tra i filosofi
Alloca i mutex globali e avvia i thread */
void	init_data(t_table *table)
{
	t_philo	**philos;
	int		i;

	i = -1;
	philos = malloc(sizeof(t_philo *) * table->num_philos);
	while (++i <= table->num_philos)
	{
		philos[i] = malloc(sizeof(t_philo));
		philos[i]->id = i + 1;
		philos[i]->meals_eaten = 0;
		philos[i]->last_meal = 0;
		philos[i]->table = table;
		if (i == 0)
			philos[i]->first_fork = malloc(sizeof(pthread_mutex_t));
		else
		{
			philos[i]->first_fork = malloc(sizeof(pthread_mutex_t));
			philos[i]->second_fork = philos[i - 1]->first_fork;
		}
		pthread_mutex_init(philos[i]->first_fork, NULL);
	}
	philos[0]->second_fork = philos[i - 1]->first_fork;
	table->print_mutex = malloc(sizeof(pthread_mutex_t));
	table->simulation_mutex = malloc(sizeof(pthread_mutex_t));
	init_thread(table, philos);
}
