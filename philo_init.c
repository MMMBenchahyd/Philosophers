/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 23:10:17 by mbenchah          #+#    #+#             */
/*   Updated: 2025/04/20 17:36:53 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_args(int argc, char **argv)
{
	if (argc < 5 || argc > 6)
		return (print_error("Error: number of args must be between 4 and 5"));
	if (!ft_isnumbre(argv[1]) || ft_atoi_up(argv[1]) < 1)
		return (print_error("number_of_philosophers between 1 and 200"));
	if (!ft_isnumbre(argv[2]))
		return (print_error("time_to_die must be an positive int"));
	if (!ft_isnumbre(argv[3]))
		return (print_error("time_to_eat must be an positive int"));
	if (!ft_isnumbre(argv[4]))
		return (print_error("time_to_sleep must be an positive int"));
	if (argc == 6 && !ft_isnumbre(argv[5]))
		return (print_error("number_of_meals must be greater than 0"));
	return (0);
}

int	init_data(t_data *data, int ac, char **av)
{
	if (check_args(ac, av))
		return (1);
	data->num_philos = ft_atoi_up(av[1]);
	if (data->num_philos > 200)
		return (print_error("Error: too many philosophers"));
	data->time_to_die = ft_atoi_up(av[2]);
	data->time_to_eat = ft_atoi_up(av[3]);
	data->time_to_sleep = ft_atoi_up(av[4]);
	if (data->time_to_die < 60 || data->time_to_sleep < 60
		|| data->time_to_eat < 60)
		return (print_error("Error: time must be 60ms or more"));
	if (ac == 6)
	{
		data->num_must_eat = ft_atoi_up(av[5]);
		if (data->num_must_eat < 1)
			return (print_error("Error: must be greater than 0."));
	}
	else
		data->num_must_eat = 0;
	return (0);
}

void	initialize_philosophers(t_data *data)
{
	int	i;

	i = 0;
	data->start_time = time_now();
	data->finish = 1;
	while (i < data->num_philos)
	{
		data->philos[i].id = i;
		data->philos[i].left_fork = i;
		data->philos[i].right_fork = (i + 1) % data->num_philos;
		data->philos[i].num_of_meals = 0;
		data->philos[i].last_meal_time = data->start_time;
		data->philos[i].data = data;
		i++;
	}
}

int	initialize_mutex(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->num_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			return (print_error("Error: Failed to initialize fork mutex."));
	}
	if (pthread_mutex_init(&data->print_mutex, NULL))
		return (print_error("Error: Failed to initialize print mutex."));
	if (pthread_mutex_init(&data->meal_mutex, NULL))
		return (print_error("Error: Failed to initialize meal mutex."));
	if (pthread_mutex_init(&data->finish_mutex, NULL))
		return (print_error("Error: Failed to initialize finish mutex."));
	return (0);
}
