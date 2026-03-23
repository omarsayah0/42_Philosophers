/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:08:00 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 13:09:26 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	thread_maker(t_init *init)
{
	int	i;
	int	j;

	i = 0;
	while (i < init->number_of_philo)
	{
		j = 0;
		if (pthread_create(&init->philos[i].thread, NULL,
				philo_think, &init->philos[i]) != 0)
		{
			while (j < i)
				pthread_join(init->philos[j++].thread, NULL);
			return (1);
		}
		i++;
	}
	return (0);
}
