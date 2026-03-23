/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 12:36:15 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 12:40:36 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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

static void	philo_sleep(t_philo *philo)
{
	long long	now;
	long long	timestamp;

	pthread_mutex_lock(&philo->init->print_lock);
	now = get_current_time();
	timestamp = now - philo->init->start_time;
	if (check_dead(philo) == 1)
	{
		pthread_mutex_unlock(&philo->init->print_lock);
		return ;
	}
	printf("%lld %d is sleeping\n", timestamp, philo->id);
	pthread_mutex_unlock(&philo->init->print_lock);
	smart_sleep(philo->init->time_to_sleep, philo->init);
}

static void	*one_philo_case(t_philo *philo)
{
	long long	now;
	long long	timestamp;
	int			dead;

	pthread_mutex_lock(philo->left_fork);
	pthread_mutex_lock(&philo->init->print_lock);
	now = get_current_time();
	timestamp = now - philo->init->start_time;
	pthread_mutex_lock(&philo->init->death_lock);
	dead = philo->init->someone_died;
	pthread_mutex_unlock(&philo->init->death_lock);
	if (!dead)
		printf("%lld %d has taken a fork\n", timestamp, philo->id);
	pthread_mutex_unlock(&philo->init->print_lock);
	while (1)
	{
		pthread_mutex_lock(&philo->init->death_lock);
		dead = philo->init->someone_died;
		pthread_mutex_unlock(&philo->init->death_lock);
		if (dead)
			break ;
		smart_sleep(1, philo->init);
	}
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}

void	*philo_think(void *arg)
{
	t_philo		*philo;
	long long	now;
	long long	timestamp;

	philo = arg;
	if (philo->init->number_of_philo == 1)
		return (one_philo_case(philo));
	while (1)
	{
		pthread_mutex_lock(&philo->init->print_lock);
		now = get_current_time();
		timestamp = now - philo->init->start_time;
		if (check_dead(philo) == 1)
		{
			pthread_mutex_unlock(&philo->init->print_lock);
			return (NULL);
		}
		printf("%lld %d is thinking\n", timestamp, philo->id);
		pthread_mutex_unlock(&philo->init->print_lock);
		philo_eat_even(philo);
		philo_sleep(philo);
	}
	return (NULL);
}
