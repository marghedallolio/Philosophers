/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdalloli <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:02:23 by mdalloli          #+#    #+#             */
/*   Updated: 2025/03/25 14:02:24 by mdalloli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/* Stampa un messaggio di errore e termina il programma */
void	exit_error(const char *err)
{
	printf("%s\n", err);
	exit(EXIT_FAILURE);
}

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc < 5 || argc > 6)
		exit_error("Wrong input, too few/many arguments");
	if (!parse_input(&table, argv))
		exit_error("Wrong input, parsing");
	init_data(&table);
	return (0);
}
