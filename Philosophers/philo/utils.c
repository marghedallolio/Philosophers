/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdalloli <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:14:05 by mdalloli          #+#    #+#             */
/*   Updated: 2025/03/25 14:14:06 by mdalloli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Stampa un messaggio sincronizzato sullo stato del filosofo
Blocca il mutex per evitare stampe concorrenti */
void	print_message(t_philo *philo, char *message, long start, int id)
{
	long	time;

	pthread_mutex_lock(philo->table->print_mutex);
	time = get_time() - start + (philo->meals_eaten - philo->meals_eaten);
	printf("%ld %d %s", time, id, message);
	pthread_mutex_unlock(philo->table->print_mutex);
}

/* Restituisce il tempo corrente in millisecondi */
long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1e3 + time.tv_usec / 1000);
}

/* Libera tutta la memoria allocata per i filosofi e in mutex associati */
void	free_philos(t_philo **philos)
{
	int	i;
	int	philo;

	i = -1;
	philo = philos[0]->table->num_philos;
	pthread_mutex_destroy(philos[0]->table->print_mutex);
	pthread_mutex_destroy(philos[0]->table->simulation_mutex);
	free(philos[0]->table->print_mutex);
	free(philos[0]->table->simulation_mutex);
	while (++i <= philo)
	{
		pthread_mutex_destroy(philos[i]->first_fork);
		free(philos[i]->first_fork);
		free(philos[i]);
	}
	free(philos);
}

/* Controlla se un filosofo e' morto 
Se si, stampa il messaggio e termina la simulazione */
int	is_philo_dead(t_philo *philos)
{
	long	time;

	pthread_mutex_lock(philos->table->simulation_mutex);
	if (philos->table->end_simulation == 1)
		return (pthread_mutex_unlock(philos->table->simulation_mutex), 1);
	if (philos->last_meal == 0)
		time = get_time() - philos->table->start_simulation;
	else
		time = get_time() - philos->last_meal;
	if (time >= philos->table->time_to_die)
	{
		philos->table->end_simulation = 1;
		print_message(philos, "died\n", philos->table->start_simulation,
			philos->id);
	}
	pthread_mutex_unlock(philos->table->simulation_mutex);
	return (0);
}

/* Verifica se tutti i filosofi hanno mangiato il numero massimo di pasti
Ritorna 1 se tutti hanno finito, altrimenti 1 */
int	all_philos_full(t_philo *philo)
{
	long	end;
	int		i;

	end = 0;
	i = -1;
	if (philo->table->nbr_limit_meals == -1)
		return (0);
	while (++i < philo->table->num_philos)
	{
		if (philo->meals_eaten >= philo->table->nbr_limit_meals)
			end++;
	}
	if (end == philo->table->num_philos)
		return (1);
	return (0);
}
