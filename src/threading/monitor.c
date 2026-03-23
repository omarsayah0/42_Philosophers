/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 12:45:33 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 19:00:29 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	print_dead(t_init *init, long long now, int i)
{
	printf("%lld %d died\n", now - init->start_time, init->philos[i].id);
	pthread_mutex_lock(&init->death_lock);
	init->someone_died = 1;
	pthread_mutex_unlock(&init->death_lock);
}

static int	check_dead(t_philo *philo)
{
	int	dead;

	pthread_mutex_lock(&philo->init->death_lock);
	dead = philo->init->someone_died;
	pthread_mutex_unlock(&philo->init->death_lock);
	if (dead)
		return (1);
	return (0);
}

static int	check_all_eat(t_init *init)
{
	int	all_full;
	int	i;

	i = 0;
	all_full = 1;
	if (init->meals_count == -1)
		return (0);
	while (i < init->number_of_philo)
	{
		pthread_mutex_lock(&init->philos[i].meal_lock);
		if (init->philos[i].meals_eaten < init->meals_count)
			all_full = 0;
		pthread_mutex_unlock(&init->philos[i++].meal_lock);
	}
	if (all_full)
	{
		pthread_mutex_lock(&init->print_lock);
		pthread_mutex_lock(&init->death_lock);
		init->someone_died = 1;
		pthread_mutex_unlock(&init->death_lock);
		pthread_mutex_unlock(&init->print_lock);
		return (1);
	}
	smart_sleep(1, init);
	return (0);
}

static int	check_philo_death(t_init *init, int i)
{
	long long	now;

	pthread_mutex_lock(&init->philos[i].meal_lock);
	now = get_current_time();
	if (now - init->philos[i].last_eat > init->time_to_die)
	{
		pthread_mutex_unlock(&init->philos[i].meal_lock);
		pthread_mutex_lock(&init->print_lock);
		if (!check_dead(&init->philos[i]))
			print_dead(init, now, i);
		pthread_mutex_unlock(&init->print_lock);
		return (1);
	}
	pthread_mutex_unlock(&init->philos[i].meal_lock);
	return (0);
}

void	*monitor_maker(void *arg)
{
	t_init	*init;
	int		i;

	init = arg;
	while (1)
	{
		i = 0;
		while (i < init->number_of_philo)
		{
			if (check_philo_death(init, i))
				return (NULL);
			i++;
		}
		if (check_all_eat(init))
			return (NULL);
	}
}
