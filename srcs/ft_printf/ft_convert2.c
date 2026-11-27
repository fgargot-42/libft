/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 18:18:37 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/23 20:27:23 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>
#include "ft_printf.h"
#include "libft.h"

void	ft_convert_d(t_printf_ctx *context, t_printf_flags *flags)
{
	int		i;
	char	*res;

	i = va_arg(context->ap, int);
	if (i >= 0 && flags->plus)
		context->count += write(context->fd, "+", 1);
	else if (i >= 0 && flags->space)
		context->count += write(context->fd, " ", 1);
	res = ft_itoa(i);
	context->count += write(context->fd, res, ft_strlen(res));
	free(res);
}

void	ft_convert_i(t_printf_ctx *context, t_printf_flags *flags)
{
	int		i;
	char	*res;

	i = va_arg(context->ap, int);
	if (i >= 0 && flags->plus)
		context->count += write(context->fd, "+", 1);
	else if (i >= 0 && flags->space)
		context->count += write(context->fd, " ", 1);
	res = ft_itoa(i);
	context->count += write(context->fd, res, ft_strlen(res));
	free(res);
}

void	ft_convert_u(t_printf_ctx *context, t_printf_flags *flags)
{
	unsigned int	nb;
	unsigned int	tmp;
	char			c[11];
	int				i;

	(void)flags;
	i = 0;
	nb = va_arg(context->ap, unsigned int);
	tmp = nb;
	while (tmp > 0)
	{
		tmp /= 10;
		i++;
	}
	if (i == 0)
		i = 1;
	c[i] = '\0';
	while (i > 0)
	{
		c[i - 1] = nb % 10 + '0';
		nb /= 10;
		i--;
	}
	context->count += write(context->fd, c, ft_strlen(c));
}

void	ft_convert_xlower(t_printf_ctx *context, t_printf_flags *flags)
{
	long	nb;
	char	*res;
	int		i;

	nb = va_arg(context->ap, int);
	res = ft_itoa_hex(nb);
	if (!res)
		return ;
	i = 0;
	if (res != 0 && flags->hash)
		context->count += write(context->fd, "0x", 2);
	while (res[i] == '0' && res[i + 1])
	{
		if (flags->zero)
			context->count += write(context->fd, "0", 1);
		i++;
	}
	context->count = write(context->fd, &res[i], ft_strlen(&res[i]));
	free(res);
}

void	ft_convert_xupper(t_printf_ctx *context, t_printf_flags *flags)
{
	long	nb;
	char	*res;
	int		i;

	nb = va_arg(context->ap, int);
	res = ft_itoa_hex(nb);
	if (!res)
		return ;
	nb = 0;
	while (res[nb])
	{
		res[nb] = ft_toupper(res[nb]);
		nb++;
	}
	i = 0;
	if (res != 0 && flags->hash)
		context->count += write(context->fd, "0X", 2);
	while (res[i] == '0' && res[i + 1])
	{
		if (flags->zero)
			context->count += write(context->fd, "0", 1);
		i++;
	}
	context->count = write(context->fd, &res[i], ft_strlen(&res[i]));
	free(res);
}
