/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_flags.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 16:07:41 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/23 22:11:52 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "ft_printf.h"

static void	get_printf_precision(const char *arg, int *i, t_printf_flags *flags)
{
	if (!arg[*i])
		return ;
	flags->precision = 0;
	while (ft_isdigit(arg[*i]))
	{
		flags->precision = flags->precision * 10 + arg[*i] - '0';
		(*i)++;
	}
}

bool	get_printf_flags(const char *arg, t_printf_flags *flags, int *i)
{
	static const char	*flag_list = "#-0. +";
	bool				status;

	ft_bzero(flags, sizeof(t_printf_flags));
	status = (arg && arg[*i] != '\0');
	if (status)
		(*i)++;
	while (status && (ft_strchr(flag_list, arg[*i]) || ft_isdigit(arg[*i])))
	{
		flags->hash |= arg[*i] == '#';
		flags->dash |= arg[*i] == '-';
		flags->zero |= arg[*i] == '0';
		flags->point |= arg[*i] == '.';
		flags->space |= arg[*i] == ' ';
		flags->plus |= arg[*i] == '+';
		if (arg[*i] == '.' && arg[*i + 1] && ft_strchr(flag_list, arg[*i + 1]))
			status = false;
		if (ft_isdigit(arg[*i]))
			get_printf_precision(arg, i, flags);
		(*i)++;
	}
	return (status);
}
