/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosopher.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 23:10:22 by mbenchah          #+#    #+#             */
/*   Updated: 2025/09/25 13:09:08 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	*start_philo(void *philosopher)
{
	t_philo	*philo;

	philo = (t_philo *)philosopher;
	if (philo->id % 2 == 0)
		ft_sleep(philo->data->time_to_eat, philo);
	while (check_finish (philo))
	{
		pthread_mutex_lock(&philo->data->forks[philo->right_fork]);
		ft_print("has taken a fork", philo);
		pthread_mutex_lock(&philo->data->forks[philo->left_fork]);
		ft_print("has taken a fork", philo);
		ft_print("is eating", philo);
		pthread_mutex_lock(&philo->data->meal_mutex);
		philo->last_meal_time = time_now();
		philo->num_of_meals++;
		pthread_mutex_unlock(&philo->data->meal_mutex);
		ft_sleep(philo->data->time_to_eat, philo);
		pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
		pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
		ft_print("is sleeping", philo);
		ft_sleep(philo->data->time_to_sleep, philo);
		ft_print("is thinking", philo);
	}
	return (NULL);
}

static void	*one_philo(void *philosopher)
{
	t_philo	*philo;

	philo = (t_philo *)philosopher;
	ft_print("has taken a fork", philo);
	ft_sleep(philo->data->time_to_die, philo);
	printf("%d %d died\n", philo->data->time_to_die, 1);
	return (NULL);
}

int	create_philos(t_data *data)
{
	t_philo	*philo;
	int		i;

	data->start_time = time_now();
	i = 0;
	if (data->num_philos == 1)
	{
		philo = &data->philos[0];
		if (pthread_create(&philo->philos_thread, NULL, one_philo, philo))
			return (print_error("Failed to create philo thread"));
		if (pthread_join(philo->philos_thread, NULL))
			return (print_error("Failed to join philo thread"), 0);
		ft_sleep(data->time_to_die, philo);
		return (1);
	}
	while (i < data->num_philos)
	{
		philo = &data->philos[i];
		if (pthread_create(&philo->philos_thread, NULL, start_philo, philo))
			return (print_error("Failed to create philo thread"));
		i++;
	}
	return (0);
}
