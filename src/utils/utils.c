/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:09:44 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 20:09:53 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_current_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000LL + tv.tv_usec / 1000);
}

void	smart_sleep(long long duration_ms, t_init *init)
{
	long long	start;

	start = get_current_time();
	while (get_current_time() - start < duration_ms)
	{
		pthread_mutex_lock(&init->death_lock);
		if (init->someone_died)
		{
			pthread_mutex_unlock(&init->death_lock);
			break ;
		}
		pthread_mutex_unlock(&init->death_lock);
		usleep(500);
	}
}

long long	philo_atoi(char *str)
{
	size_t		i;
	int			sign;
	long long	num;

	i = 0;
	sign = 1;
	num = 0;
	while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		num = num * 10 + (str[i] - '0');
		i++;
	}
	return (num * sign);
}
