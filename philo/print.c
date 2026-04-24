/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:02:15 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:04:15 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

void	print_action(t_philo *philo, const char *msg)
{
	t_data	*data;

	data = philo->data;
	pthread_mutex_lock(&data->print_mutex);
	if (is_sim_end(data) == 0)
		printf("%ld %d %s\n", elapsed_ms(data), philo->id, msg);
	pthread_mutex_unlock(&data->print_mutex);
}
