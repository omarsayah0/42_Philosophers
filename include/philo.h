/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oaletham <oaletham@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 14:09:39 by oaletham          #+#    #+#             */
/*   Updated: 2025/11/12 20:10:22 by oaletham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>
#include <limits.h>

typedef struct s_philo	t_philo;

typedef struct s_init
{
	long long		number_of_philo;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	long long		meals_count;
	long long		someone_died;
	long long		start_time;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	death_lock;
	t_philo			*philos;
}	t_init;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_eat;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	meal_lock;
	t_init			*init;
}	t_philo;

long long	philo_atoi(char *str);
int			init_value(t_init *init, int argc, char **argv);
int			set_forks(t_init *init);
void		clean_forks(t_init *init);
int			set_philo(t_init *init);
int			thread_maker(t_init *init);
int			monitor_thread(t_init *init);
void		*philo_think(void *arg);
long long	get_current_time(void);
void		smart_sleep(long long duration_ms, t_init *init);
void		philo_eat_even(t_philo *philo);
void		*monitor_maker(void *arg);