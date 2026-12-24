/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 08:14:22 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/23 06:54:37 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_ms_time	get_time_ms(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((t_ms_time)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000));
}

t_ms_time	elapsed_time(t_ms_time start_time)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((t_ms_time)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000) - start_time);
}

void	deadline_ms(struct timespec *ts, int ms)
{
	clock_gettime(CLOCK_REALTIME, ts);
	ts->tv_sec += ms / 1000;
	ts->tv_nsec += (ms % 1000) * 1000000L;
	if (ts->tv_nsec >= 1000000000L)
	{
		ts->tv_sec++;
		ts->tv_nsec -= 1000000000L;
	}
}

int	sim_sleep(t_simulation *sim, int ms)
{
	struct timespec	ts;
	int				stopped;

	clock_gettime(CLOCK_REALTIME, &ts);
	ts.tv_sec += ms / 1000;
	ts.tv_nsec += (ms % 1000) * 1000000L;
	if (ts.tv_nsec >= 1000000000L)
	{
		ts.tv_sec++;
		ts.tv_nsec -= 1000000000L;
	}
	pthread_mutex_lock(&sim->stop_mutex);
	while (!sim->stopped
		&& pthread_cond_timedwait(
			&sim->stop_condition,
			&sim->stop_mutex,
			&ts) == 0)
		;
	stopped = sim->stopped;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (!stopped);
}
