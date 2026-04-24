/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:02:05 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:02:07 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	set_last_meal(t_philo *p)
{
	pthread_mutex_lock(&p->data->state_mutex);
	p->last_meal_ms = get_time_ms();
	pthread_mutex_unlock(&p->data->state_mutex);
}

static void	inc_meals(t_philo *p)
{
	pthread_mutex_lock(&p->data->state_mutex);
	p->meals_eaten += 1;
	pthread_mutex_unlock(&p->data->state_mutex);
}

static int	take_forks(t_philo *p)
{
	if (p->data->num_philo == 1)
	{
		pthread_mutex_lock(p->left_fork);
		print_action(p, "has taken a fork");
		while (is_sim_end(p->data) == 0)
			usleep(1000);
		pthread_mutex_unlock(p->left_fork);
		return (0);
	}
	if (p->id % 2 == 0)
	{
		pthread_mutex_lock(p->right_fork);
		print_action(p, "has taken a fork");
		pthread_mutex_lock(p->left_fork);
		print_action(p, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(p->left_fork);
		print_action(p, "has taken a fork");
		pthread_mutex_lock(p->right_fork);
		print_action(p, "has taken a fork");
	}
	return (1);
}

static void	drop_forks(t_philo *p)
{
	if (p->data->num_philo == 1)
		return ;
	pthread_mutex_unlock(p->left_fork);
	pthread_mutex_unlock(p->right_fork);
}

void	*philo_routine(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	stagger_start(p);
	while (is_sim_end(p->data) == 0)
	{
		if (take_forks(p) == 0)
			return (NULL);
		set_last_meal(p);
		print_action(p, "is eating");
		ft_usleep_ms(p->data, p->data->time_to_eat);
		inc_meals(p);
		drop_forks(p);
		if (is_sim_end(p->data) != 0)
			break ;
		print_action(p, "is sleeping");
		ft_usleep_ms(p->data, p->data->time_to_sleep);
		if (is_sim_end(p->data) != 0)
			break ;
		print_action(p, "is thinking");
		think_wait(p);
	}
	return (NULL);
}
