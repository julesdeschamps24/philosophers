#ifndef UTILS_H
# define UTILS_H

# include "philo.h"
# include <stdlib.h>

void	*ft_calloc(size_t nmemb, size_t size);
size_t	ms_time_of_day(void);
void	protect_ms_sleep(size_t ms, t_philo *th);
int		ft_atoi(const char *nptr);
size_t	ft_strlen(const char *str);

#endif
