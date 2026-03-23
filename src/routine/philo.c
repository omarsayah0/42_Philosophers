/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:11:43 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 12:34:05 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	set_philo(t_init *init)
{
	int	i;

	i = 0;
	init->philos = malloc(sizeof(t_philo) * init->number_of_philo);
	if (!init->philos)
		return (1);
	while (i < init->number_of_philo)
	{
		init->philos[i].id = i + 1;
		init->philos[i].left_fork = &init->forks[i];
		init->philos[i].right_fork = &init->forks[(i + 1)
			% init->number_of_philo];
		init->philos[i].init = init;
		init->philos[i].meals_eaten = 0;
		init->philos[i].last_eat = get_current_time();
		pthread_mutex_init(&init->philos[i].meal_lock, NULL);
		i++;
	}
	return (0);
}
