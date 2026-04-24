/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:01:16 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:01:19 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdlib.h>

static void	destroy_forks(t_data *data, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
}

static int	init_mutexes(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			destroy_forks(data, i);
			return (0);
		}
		i++;
	}
	if (pthread_mutex_init(&data->print_mutex, NULL) != 0)
	{
		destroy_forks(data, data->num_philo);
		return (0);
	}
	if (pthread_mutex_init(&data->state_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->print_mutex);
		destroy_forks(data, data->num_philo);
		return (0);
	}
	return (1);
}

static void	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].left_fork = &data->forks[i];
		data->philos[i].right_fork = &data->forks[(i + 1) % data->num_philo];
		data->philos[i].last_meal_ms = data->start_ms;
		data->philos[i].meals_eaten = 0;
		data->philos[i].data = data;
		i++;
	}
}

static int	alloc_tables(t_data *data)
{
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philo);
	if (data->forks == NULL)
		return (0);
	data->philos = malloc(sizeof(t_philo) * data->num_philo);
	if (data->philos == NULL)
	{
		free(data->forks);
		data->forks = NULL;
		return (0);
	}
	return (1);
}

int	init_data(t_data *data)
{
	data->sim_end = 0;
	data->forks = NULL;
	data->philos = NULL;
	data->start_ms = get_time_ms();
	if (alloc_tables(data) == 0)
		return (0);
	if (init_mutexes(data) == 0)
	{
		free(data->philos);
		free(data->forks);
		data->forks = NULL;
		data->philos = NULL;
		return (0);
	}
	init_philos(data);
	return (1);
}
