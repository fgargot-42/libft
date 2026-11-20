/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 03:01:04 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/21 00:20:36 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>
#include "ft_printf.h"
#include "libft.h"

void	ft_convert_f(t_printf_ctx *context)
{
	double	i;
	char	*res;

	i = va_arg(context->ap, double);
	res = ft_itoa(i);
	context->count += write(context->fd, res, ft_strlen(res));
	free(res);
}
