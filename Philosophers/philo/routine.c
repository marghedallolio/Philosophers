/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdalloli <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 16:17:08 by mdalloli          #+#    #+#             */
/*   Updated: 2025/03/25 16:17:11 by mdalloli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Gestisce il caso particolare in cui c'e' solo un filosofo 
Simula l'attesa fino alla morte, poiche' non potra' mai mangiare*/
int	one_philo(t_philo *philo)
{
	print_message(philo, "is sleeping\n", philo->table->start_simulation,
		philo->id);
	usleep((philo->table->time_to_die + 1) * 1000);
	is_philo_dead(philo);
	return (0);
}

/* Gestisce l'azione del filosofo che mangia
Blocca i mutex delle due forchette, aggiorna lo stato e gestisce il sonno */
int	philo_eats(t_philo *philo)
{
	pthread_mutex_lock(philo->first_fork);
	if (is_philo_dead(philo) == 1 || all_philos_full(philo) == 1)
		return (pthread_mutex_unlock(philo->first_fork), 1);
	pthread_mutex_lock(philo->second_fork);
	if (is_philo_dead(philo) == 1 || all_philos_full(philo) == 1)
		return (pthread_mutex_unlock(philo->first_fork),
			pthread_mutex_unlock(philo->second_fork), 1);
	print_message(philo, "has taken a fork\n", philo->table->start_simulation,
		philo->id);
	print_message(philo, "has taken a fork\n", philo->table->start_simulation,
		philo->id);
	philo->last_meal = get_time();
	print_message(philo, "is eating\n", philo->table->start_simulation,
		philo->id);
	philo->meals_eaten++;
	usleep(philo->table->time_to_eat * 1000);
	pthread_mutex_unlock(philo->first_fork);
	pthread_mutex_unlock(philo->second_fork);
	if (philo_sleeps(philo) == 1)
		return (1);
	return (0);
}

/* Gestisce l'azione del filosofo che pensa
Verifica prima se e' morto o se tutti i filosofi sono sazi */
int	philo_thinks(t_philo *philo)
{
	if (is_philo_dead(philo) == 1 || all_philos_full(philo) == 1)
		return (1);
	print_message(philo, "is thinking\n", philo->table->start_simulation,
		philo->id);
	return (0);
}

/* Gestisce l'azione del filosofo che dorme
Dopo il sonno, passa al pensiero */
int	philo_sleeps(t_philo *philo)
{
	if (is_philo_dead(philo) == 1 || all_philos_full(philo) == 1)
		return (1);
	print_message(philo, "is sleeping\n", philo->table->start_simulation,
		philo->id);
	usleep(philo->table->time_to_sleep * 1000);
	if (philo_thinks(philo) == 1)
		return (1);
	return (0);
}

/* Routine principale del thread di ogni filosofo
Alterna mangiare, dormire e pensare finche' un filosofo non muore 
(o finisce i pasti) */
void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(philo->table->time_to_sleep * 1000);
	while (1)
	{
		if (philo->table->num_philos == 1)
		{
			one_philo(philo);
			break ;
		}
		else if (philo_eats(philo) == 1)
			break ;
	}
	return (philo);
}
