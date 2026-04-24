/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssugaya <ssugaya@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:04:03 by ssugaya           #+#    #+#             */
/*   Updated: 2026/04/24 18:04:05 by ssugaya          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	long			last_meal_ms;
	int				meals_eaten;
	t_data			*data;
}	t_philo;

typedef struct s_data
{
	int				num_philo;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;

	long			start_ms;
	int				sim_end;

	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	state_mutex;

	t_philo			*philos;
}	t_data;

/* parse.c */
int		parse_args(t_data *data, int argc, char **argv);

/* init.c */
int		init_data(t_data *data);
void	destroy_data(t_data *data);

/* start_threads.c */
int		start_threads(t_data *data);

/* state.c */
int		is_sim_end(t_data *data);
void	set_sim_end(t_data *data);

/* print.c */
void	print_action(t_philo *philo, const char *msg);

/* time_utils.c */
long	get_time_ms(void);
long	elapsed_ms(t_data *data);
void	stagger_start(t_philo *p);
void	think_wait(t_philo *p);
void	ft_usleep_ms(t_data *data, long ms);

/* routines */
void	*philo_routine(void *arg);
void	*monitor_routine(void *arg);

#endif
