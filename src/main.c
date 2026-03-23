/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:22:04 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 19:39:05 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	run_simulation(t_init *init)
{
	int	i;

	init->start_time = get_current_time();
	if (thread_maker(init) == 1)
		return (1);
	if (monitor_thread(init) == 1)
	{
		i = 0;
		while (i < init->number_of_philo)
			pthread_join(init->philos[i++].thread, NULL);
		return (1);
	}
	i = 0;
	while (i < init->number_of_philo)
		pthread_join(init->philos[i++].thread, NULL);
	return (0);
}

static void	cleanup(t_init *init)
{
	int	i;

	i = 0;
	clean_forks(init);
	while (i < init->number_of_philo)
	{
		if (init->philos)
			pthread_mutex_destroy(&init->philos[i].meal_lock);
		i++;
	}
	pthread_mutex_destroy(&init->death_lock);
	pthread_mutex_destroy(&init->print_lock);
	if (init->philos)
		free(init->philos);
}

int	monitor_thread(t_init *init)
{
	pthread_t	monitor;

	if (pthread_create(&monitor, NULL, monitor_maker, init) != 0)
		return (1);
	pthread_join(monitor, NULL);
	return (0);
}

int	main(int argc, char **argv)
{
	t_init	init;

	if (argc <= 4)
		return (1);
	if (init_value(&init, argc, argv) == -1)
		return (1);
	if (set_forks(&init) == 1)
	{
		pthread_mutex_destroy(&init.print_lock);
		pthread_mutex_destroy(&init.death_lock);
		return (1);
	}
	if (set_philo(&init) == 1)
	{
		cleanup(&init);
		return (1);
	}
	if (run_simulation(&init) == 1)
	{
		cleanup(&init);
		return (1);
	}
	cleanup(&init);
	return (0);
}
