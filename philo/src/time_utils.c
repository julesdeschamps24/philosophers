/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: judescha <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:44:08 by judescha          #+#    #+#             */
/*   Updated: 2025/05/24 09:44:13 by judescha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "message.h"
#include "philo.h"
#include "unistd.h"

size_t	ms_time_of_day(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
	{
		write(2, GTOD_ERR, sizeof(GTOD_ERR));
		return (-1);
	}
	return (((tv.tv_sec % 10000) * 1000) + tv.tv_usec / 1000);
}

void	protect_ms_sleep(size_t ms, t_philo *th)
{
	size_t	start;

	start = ms_time_of_day();
	while ((ms_time_of_day() - start) < ms)
	{
		if (th != NULL)
		{
			if (check_end(th) == 1)
				return ;
		}
		usleep(500);
	}
}
