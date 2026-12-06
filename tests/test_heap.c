#include "codexion.h"
#include <stdlib.h>

static int	less(t_request a, t_request b)
{
	if (a.key != b.key)
		return (a.key < b.key);
	return (a.coder_id < b.coder_id);
}

static t_request	make_req(int mode, long long *tick)
{
	t_request	r;

	if (rand() % 2 == 0)
		(*tick)++;
	if (mode == 0)
		r.key = *tick;
	else
		r.key = rand() % 8;
	r.coder_id = rand() % 5 + 1;
	return (r);
}

static int	check_pop(t_heap *h, t_request *ref, int *rc)
{
	t_request	got;
	t_request	peek;
	int			min;
	int			i;

	min = 0;
	for (i = 1; i < *rc; i++)
		if (less(ref[i], ref[min]))
			min = i;
	if (heap_peek(h, &peek) != 0 || heap_pop(h, &got) != 0)
		return (1);
	if (peek.key != got.key || peek.coder_id != got.coder_id)
		return (1);
	if (got.key != ref[min].key || got.coder_id != ref[min].coder_id)
		return (1);
	ref[min] = ref[*rc - 1];
	(*rc)--;
	return (0);
}

static int	run(int mode, int cap, int ops)
{
	t_heap		h;
	t_request	*ref;
	long long	tick;
	int			rc;
	int			bad;
	int			i;

	if (heap_init(&h, cap) != 0)
		return (1);
	ref = malloc(sizeof(t_request) * cap);
	tick = 0;
	rc = 0;
	bad = 0;
	for (i = 0; i < ops && !bad; i++)
	{
		if (rc == 0 || (rc < cap && rand() % 2))
		{
			ref[rc] = make_req(mode, &tick);
			bad = heap_push(&h, ref[rc]);
			rc++;
		}
		else
			bad = check_pop(&h, ref, &rc);
	}
	while (!bad && rc > 0)
		bad = check_pop(&h, ref, &rc);
	if (h.size != 0)
		bad = 1;
	heap_destroy(&h);
	free(ref);
	return (bad != 0);
}

static int	edge_tests(void)
{
	t_heap		h;
	t_request	r;
	t_request	out;
	int			bad;

	bad = heap_init(&h, 2);
	bad |= (heap_pop(&h, &out) == 0);
	bad |= (heap_peek(&h, &out) == 0);
	r.key = 5;
	r.coder_id = 3;
	bad |= heap_push(&h, r);
	r.coder_id = 1;
	bad |= heap_push(&h, r);
	r.coder_id = 2;
	bad |= (heap_push(&h, r) == 0);
	bad |= heap_pop(&h, &out) || out.coder_id != 1;
	bad |= heap_pop(&h, &out) || out.coder_id != 3;
	bad |= (heap_pop(&h, &out) == 0);
	heap_destroy(&h);
	bad |= (heap_init(&h, 0) == 0);
	return (bad != 0);
}

int	main(int argc, char **argv)
{
	int caps[4];
	int c;
	int m;
	int bad;

	caps[0] = 2;
	caps[1] = 3;
	caps[2] = 16;
	caps[3] = 1000;
	srand(argc > 1 ? atoi(argv[1]) : 1);
	bad = edge_tests();
	printf("edge cases: %s\n", bad ? "FAIL" : "OK");
	for (c = 0; c < 4; c++)
	{
		for (m = 0; m < 2; m++)
		{
			bad |= run(m, caps[c], 200000);
			printf("cap=%d %s-like keys: %s\n", caps[c],
				m == 0 ? "fifo" : "edf", bad ? "FAIL" : "OK");
		}
	}
	printf(bad ? "SOME FAILED\n" : "ALL OK\n");
	return (bad);
}
