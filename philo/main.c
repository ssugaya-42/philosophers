/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:01:27 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:03:30 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>

static int	print_usage(void)
{
	printf("Usage: ./philo n_philo t_die t_eat t_sleep [must_eat]\n");
	return (1);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (parse_args(&data, argc, argv) == 0)
		return (print_usage());
	if (init_data(&data) == 0)
	{
		printf("Error: init failed\n");
		return (1);
	}
	if (start_threads(&data) == 0)
	{
		printf("Error: thread create failed\n");
		destroy_data(&data);
		return (1);
	}
	destroy_data(&data);
	return (0);
}
