#include "philo.h"
#include <stdio.h>
#include <unistd.h>

void exit_msg(void *ptr, char *msg, int floor)
{
	t_table *tab;

	write(2, msg, ft_strlen(msg));
	if(floor == 1)
	{
		tab = (t_table *)ptr;
	}
	exit(1);
}
