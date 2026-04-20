#include "philo.h"

long get_time_ms(void)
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

void	ft_usleep_ms(long ms)
{
	if (ms <= 0)
		return ;
	usleep((useconds_t)(ms * 200));
}
