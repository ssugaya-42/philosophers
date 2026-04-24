/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:02:38 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:02:41 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;
	long			ms;

	gettimeofday(&tv, NULL);
	ms = (tv.tv_sec * 1000L) + (tv.tv_usec / 1000L);
	return (ms);
}

long	elapsed_ms(t_data *data)
{
	return (get_time_ms() - data->start_ms);
}

void	stagger_start(t_philo *p)
{
	long	delay_ms;

	if (p->data->num_philo < 2 || p->id % 2 != 0)
		return ;
	delay_ms = p->data->time_to_eat / 2;
	if (delay_ms == 0)
		delay_ms = 1;
	ft_usleep_ms(p->data, delay_ms);
}

void	think_wait(t_philo *p)
{
	long	last_meal_ms;
	long	wait_ms;

	if (p->data->num_philo % 2 == 0)
		return ;
	pthread_mutex_lock(&p->data->state_mutex);
	last_meal_ms = p->last_meal_ms;
	pthread_mutex_unlock(&p->data->state_mutex);
	wait_ms = p->data->time_to_die - (get_time_ms() - last_meal_ms);
	wait_ms /= 2;
	if (wait_ms <= 0)
		return ;
	ft_usleep_ms(p->data, wait_ms);
}

void	ft_usleep_ms(t_data *data, long ms)
{
	long	start;

	if (ms <= 0)
		return ;
	start = get_time_ms();
	while (is_sim_end(data) == 0 && get_time_ms() - start < ms)
		usleep(500);
}
