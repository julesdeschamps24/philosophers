#include "philo.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int	error_handler(char *err_msg, t_table *ptr, int size)
{
	if (err_msg != NULL)
		write(2, err_msg, ft_strlen(err_msg));
	if (ptr != NULL)
		free_table(ptr, size);
	return (1);
}
