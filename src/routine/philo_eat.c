/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_eat.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:04:53 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 18:53:08 by oaletham         ###   ########.fr       */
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

static void	philo_eat_print(t_philo *philo)
{
	long long	now;
	long long	timestamp;

	pthread_mutex_lock(&philo->meal_lock);
	philo->last_eat = get_current_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_lock);
	now = get_current_time();
	timestamp = now - philo->init->start_time;
	if (!check_dead(philo))
		printf("%lld %d has taken a fork\n", timestamp, philo->id);
	if (!check_dead(philo))
		printf("%lld %d is eating\n", timestamp, philo->id);
}

static void	philo_eat_odd(t_philo *philo)
{
	long long	now;
	long long	timestamp;

	pthread_mutex_lock(philo->left_fork);
	pthread_mutex_lock(&philo->init->print_lock);
	now = get_current_time();
	timestamp = now - philo->init->start_time;
	if (!check_dead(philo))
		printf("%lld %d has taken a fork\n", timestamp, philo->id);
	pthread_mutex_unlock(&philo->init->print_lock);
	pthread_mutex_lock(philo->right_fork);
	pthread_mutex_lock(&philo->init->print_lock);
	philo_eat_print(philo);
	pthread_mutex_unlock(&philo->init->print_lock);
	smart_sleep(philo->init->time_to_eat, philo->init);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	philo_eat_even(t_philo *philo)
{
	long long	now;
	long long	timestamp;

	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		pthread_mutex_lock(&philo->init->print_lock);
		now = get_current_time();
		timestamp = now - philo->init->start_time;
		if (!check_dead(philo))
			printf("%lld %d has taken a fork\n", timestamp, philo->id);
		pthread_mutex_unlock(&philo->init->print_lock);
		pthread_mutex_lock(philo->left_fork);
		pthread_mutex_lock(&philo->init->print_lock);
		philo_eat_print(philo);
		pthread_mutex_unlock(&philo->init->print_lock);
		smart_sleep(philo->init->time_to_eat, philo->init);
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);
	}
	else
		philo_eat_odd(philo);
}
