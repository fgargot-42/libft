/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 03:01:04 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/23 21:56:22 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>
#include "ft_printf.h"
#include "libft.h"

void	ft_convert_f(t_printf_ctx *context, t_printf_flags *flags)
{
	double	i;
	int		precision;
	char	*res;

	precision = flags->precision;
	if (!flags->point)
		precision = 6;
	i = va_arg(context->ap, double);
	res = ft_dtoa(i, precision);
	if (i >= 0 && flags->plus)
		context->count += write(context->fd, "+", 1);
	else if (i >= 0 && flags->space)
		context->count += write(context->fd, " ", 1);
	context->count += write(context->fd, res, ft_strlen(res));
	free(res);
}

void	ft_convert_percent(t_printf_ctx *context, t_printf_flags *flags)
{
	(void)flags;
	context->count += write(context->fd, "%", 1);
}
