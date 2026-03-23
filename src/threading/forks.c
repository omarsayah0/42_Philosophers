/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 12:40:55 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 12:42:31 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	set_forks(t_init *init)
{
	int	i;
	int	j;

	i = 0;
	init->forks = malloc(sizeof(pthread_mutex_t) * init->number_of_philo);
	if (!init->forks)
		return (1);
	while (i < init->number_of_philo)
	{
		if (pthread_mutex_init(&init->forks[i], NULL) != 0)
		{
			j = 0;
			while (j < i)
				pthread_mutex_destroy(&init->forks[j++]);
			free (init->forks);
			return (1);
		}
		i++;
	}
	return (0);
}

void	clean_forks(t_init *init)
{
	int	i;

	i = 0;
	while (i < init->number_of_philo)
		pthread_mutex_destroy(&init->forks[i++]);
	free(init->forks);
}
