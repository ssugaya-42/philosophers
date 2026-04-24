/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_threads.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:02:22 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:02:24 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	join_philos(t_data *data, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
}

static void	set_start_time(t_data *data)
{
	int	i;

	data->start_ms = get_time_ms();
	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].last_meal_ms = data->start_ms;
		i++;
	}
}

int	start_threads(t_data *data)
{
	pthread_t	monitor;
	int			i;

	set_start_time(data);
	i = 0;
	while (i < data->num_philo)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				philo_routine, &data->philos[i]) != 0)
		{
			set_sim_end(data);
			join_philos(data, i);
			return (0);
		}
		i++;
	}
	if (pthread_create(&monitor, NULL, monitor_routine, data) != 0)
	{
		set_sim_end(data);
		join_philos(data, data->num_philo);
		return (0);
	}
	pthread_join(monitor, NULL);
	join_philos(data, data->num_philo);
	return (1);
}
