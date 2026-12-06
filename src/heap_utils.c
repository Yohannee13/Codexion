/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:16:07 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/06 16:36:41 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	req_less(const t_request *a, const t_request *b)
{
	if (a->key != b->key)
		return (a->key < b->key);
	return (a->coder_id < b->coder_id);
}

static void	req_swap(t_request *a, t_request *b)
{
	t_request	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

void	sift_up(t_heap *h, int i)
{
	int	parent;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!req_less(&h->data[i], &h->data[parent]))
			return ;
		req_swap(&h->data[i], &h->data[parent]);
		i = parent;
	}
}

void	sift_down(t_heap *h, int i)
{
	int	smallest;
	int	child;

	while (1)
	{
		smallest = i;
		child = 2 * i + 1;
		if (child < h->size && req_less(&h->data[child], &h->data[smallest]))
			smallest = child;
		child = 2 * i + 2;
		if (child < h->size && req_less(&h->data[child], &h->data[smallest]))
			smallest = child;
		if (smallest == i)
			return ;
		req_swap(&h->data[smallest], &h->data[i]);
		i = smallest;
	}
}
