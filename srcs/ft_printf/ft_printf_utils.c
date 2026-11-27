/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 02:53:21 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/23 21:41:20 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "ft_printf.h"

int	ft_print_regular(const char *s, t_printf_ctx *context)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != '%')
		len++;
	context->count += write(context->fd, s, len);
	return (len);
}

char	*ft_itoa_hex(long nb)
{
	char	*s;
	char	c;
	size_t	i;

	s = malloc(sizeof(char) * (sizeof(nb) * 2 + 1));
	if (!s)
		return (NULL);
	i = 0;
	while (i < sizeof(nb) * 2)
	{
		c = nb >> (((sizeof(nb) * 2) - 1 - i) * 4) & 0xf;
		if (c >= 10)
			c += 'a' - 10;
		else
			c += '0';
		s[i] = c;
		i++;
	}
	s[i] = 0;
	return (s);
}

static int	get_convert_index(const char c)
{
	static const char	*convert_str = "cspdiuxXf%";
	int					i;
	
	i = 0;
	while (convert_str[i])
	{
		if (c == convert_str[i])
			return (i);
		i++;
	}
	return (-1);
}

int	ft_print_arg(const char *str, t_printf_ctx *context, int i)
{
	int							old_i;
	int							func_i;
	t_printf_flags				flags;
	bool						flag_status;
	static const t_convert_fn	func[] = {ft_convert_c, ft_convert_s,
		ft_convert_p, ft_convert_d, ft_convert_i, ft_convert_u,
		ft_convert_xlower, ft_convert_xupper, ft_convert_f, ft_convert_percent};

	old_i = i;
	flag_status = get_printf_flags(str, &flags, &i);
	func_i = -1;
	if (flag_status)
		func_i = get_convert_index(str[i]);
	if (func_i != -1)
		func[func_i](context, &flags);	
	else
		context->count += write(context->fd, &str[old_i], i - old_i);
	return (i + 1);
}
