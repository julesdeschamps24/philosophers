#ifndef UTILS_H
# define UTILS_H

# include <stdlib.h>

void	*ft_calloc(size_t nmemb, size_t size);
size_t	ms_time_of_day(void);
void	ms_sleep(size_t ms);
int		ft_atoi(const char *nptr);
size_t	ft_strlen(const char *str);

#endif
