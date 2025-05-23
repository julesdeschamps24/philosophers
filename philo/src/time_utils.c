#include "philo.h"
#include "message.h"
#include "unistd.h"
#include <stddef.h>


size_t	ms_time_of_day(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
	{
		write(2, GTOD_ERR, sizeof(GTOD_ERR));
		return (-1);
	}
	// printf("sec: %zu\n", tv.tv_sec);
	// printf("usec: %zu\n", tv.tv_usec);
	// printf("ms sec: %zu\n", (((tv.tv_sec % 10000) * 1000) + tv.tv_usec
	// / 1000));
	return (((tv.tv_sec % 10000) * 1000) + tv.tv_usec / 1000);
}

void	ms_sleep(size_t ms)
{
	size_t	start;

	start = ms_time_of_day();
	while ((ms_time_of_day() - start) < ms)
		usleep(500);
}
