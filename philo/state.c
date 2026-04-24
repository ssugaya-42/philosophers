#include "philo.h"

int	is_sim_end(t_data *data)
{
	int	end;

	pthread_mutex_lock(&data->state_mutex);
	end = data->sim_end;
	pthread_mutex_unlock(&data->state_mutex);
	return (end);
}

void	set_sim_end(t_data *data)
{
	pthread_mutex_lock(&data->state_mutex);
	data->sim_end = 1;
	pthread_mutex_unlock(&data->state_mutex);
}
