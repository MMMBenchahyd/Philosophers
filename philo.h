/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mbenchah <mbenchah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 23:09:08 by mbenchah          #+#    #+#             */
/*   Updated: 2025/04/16 14:55:11 by mbenchah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <pthread.h>
# include <unistd.h>
# include <sys/time.h>
# include <limits.h>

typedef struct s_philos
{
	int				id;
	int				left_fork;
	int				right_fork;
	int				num_of_meals;
	long long		last_meal_time;
	pthread_t		philos_thread;
	struct s_data	*data;
}					t_philo;

typedef struct s_data
{
	int				num_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				num_must_eat;
	long long		start_time;
	int				finish;
	t_philo			philos[200];
	pthread_mutex_t	forks[200];
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	finish_mutex;

}					t_data;

int			ft_isnumbre(char *str);
int			print_error(char *message);
long		ft_atoi_up(const char *nptr);
long long	time_now(void);

int			init_data(t_data *data, int ac, char **av);
void		initialize_philosophers(t_data *data);
int			initialize_mutex(t_data *data);

int			ft_destroy(t_data *data);
int			ft_strcmp(const char *str1, const char *str2);

void		ft_print(char *msg, t_philo *philo);
void		ft_sleep(time_t ms, t_philo *philo);
void		monitor(t_data *data);
int			create_philos(t_data *data);
int			check_finish(t_philo *philo);
void		finsh_philo(t_data *data);

#endif
