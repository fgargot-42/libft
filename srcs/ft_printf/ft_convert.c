/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 16:56:08 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/23 20:19:08 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>
#include "libft.h"
#include "ft_printf.h"

void	ft_convert_c(t_printf_ctx *context, t_printf_flags *flags)
{
	char	c;

	(void)flags;
	c = va_arg(context->ap, int);
	context->count += write(context->fd, &c, 1);
}

void	ft_convert_s(t_printf_ctx *context, t_printf_flags *flags)
{
	char	*s;

	(void)flags;
	s = va_arg(context->ap, char *);
	if (!s)
		context->count += write(context->fd, "(null)", 6);
	else
		context->count += write(context->fd, s, ft_strlen(s));
}

void	ft_convert_p(t_printf_ctx *context, t_printf_flags *flags)
{
	void	*p;
	int		i;
	char	*res;

	(void)flags;
	p = va_arg(context->ap, void *);
	if (!p)
	{
		context->count += write(context->fd, "(nil)", 5);
		return ;
	}
	context->count += write(context->fd, "0x", 2);
	res = ft_ptrtoa(p);
	i = 0;
	while (res[i] && res[i] == '0')
		i++;
	context->count += write(context->fd, &res[i], ft_strlen(&res[i]));
	free(res);
}
