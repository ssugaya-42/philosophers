#include "philo.h"
#include <stdlib.h>

void	destroy_data(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->state_mutex);
	free(data->forks);
	free(data->philos);
	data->forks = NULL;
	data->philos = NULL;
}
