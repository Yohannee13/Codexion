/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 17:18:23 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/05 15:44:36 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>

# define SLICE_US 1000

typedef enum e_sched
{
	SCH_FIFO,
	SCH_EDF
}						t_sched;

typedef struct s_params
{
	int					n_coders;
	int					burnout_ms;
	int					compile_ms;
	int					debug_ms;
	int					refactor_ms;
	int					n_compiles_required;
	int					cooldown_ms;
	t_sched				scheduler;
}						t_params;

typedef struct s_request
{
	long long			key;
	int					coder_id;
}						t_request;

typedef struct s_heap
{
	t_request			*data;
	int					size;
	int					capacity;
}						t_heap;

typedef struct s_dongle
{
	pthread_mutex_t		mtx;
	int					held;
	long long			available_at;
	t_heap				queue;
}						t_dongle;

typedef struct s_sim	t_sim;

typedef struct s_coder
{
	int					id;
	int					left;
	int					right;
	int					first;
	int					second;
	pthread_t			thread;
	pthread_mutex_t		mtx;
	pthread_cond_t		cond;
	long long			last_compile_start;
	int					compile_count;
	long long			wake_seq;
	t_sim				*sim;
}						t_coder;

struct					s_sim
{
	t_params			params;
	long long			start_time;
	pthread_mutex_t		log_mtx;
	int					stop;
	int					go;
	t_coder				*coders;
	t_dongle			*dongles;
	pthread_t			monitor;
	int					log_init;
	int					n_coders_init;
	int					n_dongles_init;
	int					n_coders_started;
};

typedef struct s_scan
{
	long long			late_last;
	int					all_done;
	int					late;
}						t_scan;

int						parse_args(int argc, char **argv, t_params *params);
void					print_error(const char *msg);
void					print_usage(void);

long long				now_us(void);
long long				elapsed_ms(long long start_us);
int						sleep_until(t_sim *sim, long long target_us);

int						is_stopped(t_sim *sim);
void					set_stop(t_sim *sim);
void					log_event(t_sim *sim, int id, const char *msg);
void					log_burnout(t_sim *sim, int id);

int						heap_init(t_heap *h, int capacity);
void					heap_destroy(t_heap *h);
int						heap_push(t_heap *h, t_request req);
int						heap_pop(t_heap *h, t_request *out);
int						heap_peek(const t_heap *h, t_request *out);
void					sift_up(t_heap *h, int i);
void					sift_down(t_heap *h, int i);

int						sim_init(t_sim *sim);
void					sim_cleanup(t_sim *sim);

int						dongle_acquire(t_sim *sim, t_coder *c);
void					dongle_release(t_sim *sim, t_coder *c);
void					pair_lock(t_sim *sim, int first, int second);
void					pair_unlock(t_sim *sim, int first, int second);
int						can_take(t_sim *sim, t_coder *c, long long now);
long long				wait_limit(t_sim *sim, t_coder *c, long long now);
long long				take_snapshot(t_coder *c);
void					wait_wake(t_coder *c, long long snap, long long limit);
void					wake_neighbour(t_sim *sim, int id);

void					*coder_routine(void *arg);
int						compile_phase(t_coder *c);
int						timed_phase(t_coder *c, const char *msg, int ms);

int						wait_start(t_sim *sim);
void					open_gate(t_sim *sim);
int						run_simulation(t_sim *sim);

void					*monitor_routine(void *arg);

#endif
