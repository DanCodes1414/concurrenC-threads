/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dqureshi <dqureshi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:44:54 by dqureshi          #+#    #+#             */
/*   Updated: 2026/12/23 06:55:38 by dqureshi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <limits.h>
# include <pthread.h>
# include <string.h>
# include <time.h>

typedef enum e_scheduler
{
	FIFO = 0,
	EDF = 1
}	t_scheduler;

typedef enum e_bool
{
	FALSE = 0,
	TRUE = 1
}	t_bool;

typedef unsigned long long	t_ms_time;

typedef struct s_queue
{
	int			coder_id;
	t_ms_time	time;
}	t_queue;

typedef struct s_config
{
	int			coders;
	int			compile_time;
	int			refactor_time;
	int			debug_time;
	int			compiles_required;
	int			dongle_cooldown;
	int			burnout_time;
	t_scheduler	scheduler;

}	t_config;

typedef struct s_dongle		t_dongle;
typedef struct s_simulation	t_simulation;

typedef struct s_coder
{
	int				id;
	int				compiles;
	t_ms_time		compile_time;
	pthread_mutex_t	compile_mutex;
	t_bool			queued;
	t_ms_time		queued_time;
	pthread_t		thread;
	t_dongle		*left;
	t_dongle		*right;
	t_simulation	*simulation;
}	t_coder;

typedef struct s_queue_time
{
	t_ms_time	time;
	t_coder		*coder;
}	t_queue_time;

// Dongle i sits between coder i - 1 (left) and coder i (right).
// Coder i holds dongle i on its left and dongle (i + 1) % n on its right.
struct s_dongle
{
	int				id;
	t_bool			aquired;
	t_ms_time		release_time;
};

struct	s_simulation
{
	t_config		*config;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		monitor;
	t_ms_time		start_ms;
	t_bool			stopped;
	pthread_cond_t	stop_condition;
	pthread_mutex_t	stop_mutex;
	pthread_cond_t	acquisition_condition;
	pthread_mutex_t	acquisition_mutex;
	pthread_mutex_t	loggerer;
};

// Init
int			init_simulation(t_simulation *simulation, t_config *config);
int			free_simulation(t_simulation *simulation);

// Simulation
int			start_simulation(t_simulation *simulation);

// Time
t_ms_time	get_time_ms(void);
t_ms_time	elapsed_time(t_ms_time start_time);
void		deadline_ms(struct timespec *ts, int ms);
int			sim_sleep(t_simulation *sim, int ms);

// Log
int			log_message(char *message, int coder_id, t_simulation *simulation);

// Monitor
void		*monitor_burnout(void *arg);
t_bool		is_stopped(t_simulation *sim);

// Dongle Management
int			aquire_dongles(t_coder *coder, t_simulation *sim);
void		release_dongles(t_coder *coder, t_simulation *sim);

#endif
