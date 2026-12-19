/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_array_insert.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 16:30:55 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/27 17:09:29 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "libft_array.h"
#include <stdbool.h>
#include <stdlib.h>

bool	extend_array(t_array *array, void (*del)(void *))
{
	void	**new_alloc;
	size_t	new_size;

	new_alloc = NULL;
	new_size = array->size;

	while (array->len >= new_size)
		new_size *= 2;
	new_alloc = ft_calloc(new_size, sizeof(void *));
	if (!new_alloc)
	{
		ft_arrayclear(array, del);
		return (false);
	}
	ft_memmove(new_alloc, array->array, array->size * sizeof(void *));
	free(array->array);
	array->array = new_alloc;
	array->size = new_size;
	return (true);
}

static size_t	array_binary_search(t_array *array, void *elem,
		int (*cmp)(void *, void *))
{
	int		diff;
	size_t	min;
	size_t	max;
	size_t	half;

	min = 0;
	max = array->len;
	while (min < max)
	{
		half = min + (max - min) / 2;
		diff = cmp(array->array[half], elem);
		if (diff < 0)
			max = half - 1;
		else
			min = half + 1;
	}
	return (min);
}

void	ft_arrayadd_sort(t_array *array, void *elem, int (*cmp)(void *, void *),
		void (*del)(void *))
{
	bool	status;
	size_t	i;

	status = true;
	if (array->len >= array->size)
		status = extend_array(array, del);
	if (!status)
		return ;
	i = array_binary_search(array, elem, cmp);
	ft_memmove(&array->array[i + 1], &array->array[i], array->len - i);
	array->array[i] = elem;
	array->len++;
}

void	ft_arrayadd_back(t_array *array, void *elem, void (*del)(void *))
{
	bool	status;

	status = true;
	if (array->len >= array->size)
		status = extend_array(array, del);
	if (!status)
		return ;
	array->array[array->len] = elem;
	array->len++;
}
