/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 07:54:42 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/23 06:55:17 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_bool	is_stopped(t_simulation *sim)
{
	t_bool	is_stopped;

	pthread_mutex_lock(&sim->stop_mutex);
	is_stopped = sim->stopped;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (is_stopped);
}

t_bool	check_coder(t_coder *coder, t_simulation *sim, int *done)
{
	t_bool	burned;

	pthread_mutex_lock(&coder->compile_mutex);
	if (coder->compiles >= sim->config->compiles_required)
	{
		(*done)++;
		pthread_mutex_unlock(&coder->compile_mutex);
		return (FALSE);
	}
	burned = elapsed_time(coder->compile_time)
		> (t_ms_time)sim->config->burnout_time;
	pthread_mutex_unlock(&coder->compile_mutex);
	if (!burned)
		return (FALSE);
	pthread_mutex_lock(&sim->loggerer);
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stopped = TRUE;
	printf("%llu %d has burned out\n", elapsed_time(sim->start_ms), coder->id);
	pthread_mutex_unlock(&sim->stop_mutex);
	pthread_mutex_unlock(&sim->loggerer);
	pthread_mutex_lock(&sim->acquisition_mutex);
	pthread_cond_broadcast(&sim->acquisition_condition);
	pthread_mutex_unlock(&sim->acquisition_mutex);
	pthread_cond_broadcast(&sim->stop_condition);
	return (TRUE);
}

void	*monitor_burnout(void *arg)
{
	int				i;
	int				done;
	t_simulation	*sim;

	sim = (t_simulation *)arg;
	while (TRUE)
	{
		done = 0;
		i = 0;
		while (i < sim->config->coders)
		{
			if (check_coder(&sim->coders[i++], sim, &done))
				return (NULL);
		}
		if (done == sim->config->coders)
			return (NULL);
		usleep(1000);
	}
}
