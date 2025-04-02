#include "philo.h"
#include "unistd.h"
#include <stddef.h>

size_t	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	ft_atoi(const char *nptr)
{
	int	i;
	int	sign;
	int	nb;

	sign = 1;
	nb = 0;
	i = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i] == '-')
			sign *= -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		nb = (nb * 10) + (nptr[i] - '0');
		i++;
	}
	nb *= sign;
	return (nb);
}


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
