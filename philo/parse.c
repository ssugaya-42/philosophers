/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:01:57 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:02:00 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <limits.h>

int	ft_isdigit(int i)
{
	if ('0' <= i && i <= '9')
		return (1);
	return (0);
}

static int	is_number_str(const char *s)
{
	int	i;

	i = 0;
	if (s[0] == '\0')
		return (0);
	while (s[i] != '\0')
	{
		if (ft_isdigit(s[i]) == 0)
			return (0);
		i++;
	}
	return (1);
}

long	ft_atoi_safe(const char *s, int *ok)
{
	long	result;
	long	tmp;
	int		i;

	result = 0;
	tmp = 0;
	i = 0;
	*ok = 1;
	while (s[i])
	{
		tmp = result * 10 + (s[i] - '0');
		if (tmp < result || tmp > INT_MAX)
		{
			*ok = 0;
			return (0);
		}
		result = tmp;
		i++;
	}
	return (result);
}

static int	set_one_value(int *dst, const char *arg)
{
	int		ok;
	long	v;

	ok = 1;
	if (is_number_str(arg) == 0)
		return (0);
	v = ft_atoi_safe(arg, &ok);
	if (ok == 0 || v <= 0)
		return (0);
	*dst = (int)v;
	return (1);
}

int	parse_args(t_data *data, int argc, char **argv)
{
	data->must_eat = -1;
	if (argc != 5 && argc != 6)
		return (0);
	if (set_one_value(&data->num_philo, argv[1]) == 0)
		return (0);
	if (set_one_value(&data->time_to_die, argv[2]) == 0)
		return (0);
	if (set_one_value(&data->time_to_eat, argv[3]) == 0)
		return (0);
	if (set_one_value(&data->time_to_sleep, argv[4]) == 0)
		return (0);
	if (argc == 6 && set_one_value(&data->must_eat, argv[5]) == 0)
		return (0);
	return (1);
}
