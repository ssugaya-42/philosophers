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