/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   func_help.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 23:10:45 by mbenchah          #+#    #+#             */
/*   Updated: 2025/04/10 00:13:49 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	time_now(void)
{
	struct timeval	timeval;

	gettimeofday(&timeval, NULL);
	return ((timeval.tv_sec * 1000) + (timeval.tv_usec / 1000));
}

long	ft_atoi_up(const char *str)
{
	unsigned long	num;
	int				s;

	num = 0;
	s = 1;
	while ((*str >= 9 && *str <= 13) || *str == 32)
		str++;
	if (*str == '+' || *str == '-')
		if (*str++ == '-')
			s *= -1;
	while (*str >= '0' && *str <= '9')
	{
		num = num * 10 + *str++ - '0';
		if (num > (long)INT_MAX)
			return (num);
	}
	return (num * s);
}

int	ft_strcmp(const char *str1, const char *str2)
{
	unsigned int	it;

	it = 0;
	while (str1[it] == str2[it] && str1[it] != '\0')
		it++;
	return ((unsigned char)str1[it] - (unsigned char)str2[it]);
}

int	ft_isnumbre(char *str)
{
	int	i;

	i = 0;
	while (str[i] == ' ')
		i++;
	if (!str[i])
		return (0);
	if (str[i] == '-')
		return (0);
	if (str[i] == '+')
		i++;
	while ('0' <= str[i] && str[i] <= '9')
		i++;
	while (str[i] == ' ')
		i++;
	if (str[i] || ft_atoi_up(str) > INT_MAX)
		return (0);
	return (1);
}
