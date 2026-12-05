/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoandria <yoandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:00:22 by yoandria          #+#    #+#             */
/*   Updated: 2026/12/05 13:17:44 by yoandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *h, int capacity)
{
	h->data = NULL;
	h->size = 0;
	h->capacity = 0;
	if (capacity < 1)
		return (-1);
	h->data = (t_request *)malloc(sizeof(t_request) * capacity);
	if (!h->data)
		return (-1);
	h->capacity = capacity;
	return (0);
}

void	heap_destroy(t_heap *h)
{
	free(h->data);
	h->data = NULL;
	h->size = 0;
	h->capacity = 0;
}

int	heap_push(t_heap *h, t_request req)
{
	if (h->size >= h->capacity)
		return (-1);
	h->data[h->size++] = req;
	sift_up(h, h->size - 1);
	return (0);
}

int	heap_pop(t_heap *h, t_request *out)
{
	if (h->size == 0)
		return (-1);
	*out = h->data[0];
	h->data[0] = h->data[--h->size];
	sift_down(h, 0);
	return (0);
}

int	heap_peek(const t_heap *h, t_request *out)
{
	if (h->size == 0)
		return (-1);
	*out = h->data[0];
	return (0);
}
