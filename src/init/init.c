/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 12:44:40 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 20:11:01 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_value(t_init *init, int argc, char **argv)
{
	init->number_of_philo = philo_atoi(argv[1]);
	init->time_to_die = philo_atoi(argv[2]);
	init->time_to_eat = philo_atoi(argv[3]);
	init->time_to_sleep = philo_atoi(argv[4]);
	if (init->number_of_philo <= 0 || init->time_to_die <= 0
		|| init->time_to_eat <= 0 || init->time_to_sleep <= 0)
		return (-1);
	if (argc == 6)
	{
		init->meals_count = philo_atoi(argv[5]);
		if (init->meals_count <= 0)
			return (-1);
	}
	else
	{
		init->meals_count = -1;
	}
	init->someone_died = 0;
	pthread_mutex_init(&init->print_lock, NULL);
	pthread_mutex_init(&init->death_lock, NULL);
	return (0);
}
