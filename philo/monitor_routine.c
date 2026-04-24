/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_routine.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:01:45 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:01:48 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

static int	all_ate_enough(t_data *data)
{
	int	i;
	int	done;

	if (data->must_eat == -1)
		return (0);
	i = 0;
	done = 1;
	pthread_mutex_lock(&data->state_mutex);
	while (i < data->num_philo)
	{
		if (data->philos[i].meals_eaten < data->must_eat)
			done = 0;
		i++;
	}
	pthread_mutex_unlock(&data->state_mutex);
	return (done);
}

static int	check_death_one(t_data *data, int i)
{
	long	now;
	long	last;

	now = get_time_ms();
	pthread_mutex_lock(&data->print_mutex);
	pthread_mutex_lock(&data->state_mutex);
	last = data->philos[i].last_meal_ms;
	if (data->sim_end == 0 && now - last >= data->time_to_die)
	{
		data->sim_end = 1;
		pthread_mutex_unlock(&data->state_mutex);
		printf("%ld %d died\n", now - data->start_ms, data->philos[i].id);
		pthread_mutex_unlock(&data->print_mutex);
		return (1);
	}
	pthread_mutex_unlock(&data->state_mutex);
	pthread_mutex_unlock(&data->print_mutex);
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (is_sim_end(data) == 0)
	{
		i = 0;
		while (i < data->num_philo && is_sim_end(data) == 0)
		{
			if (check_death_one(data, i) == 1)
				return (NULL);
			i++;
		}
		if (all_ate_enough(data) == 1)
		{
			pthread_mutex_lock(&data->print_mutex);
			set_sim_end(data);
			pthread_mutex_unlock(&data->print_mutex);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
