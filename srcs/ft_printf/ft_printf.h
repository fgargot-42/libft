/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 18:51:53 by fgargot           #+#    #+#             */
/*   Updated: 2026/11/23 21:31:05 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdbool.h>
# include <sys/types.h>

typedef struct s_printf_ctx
{
	int		fd;
	ssize_t	count;
	ssize_t	size;
	va_list	ap;
}	t_printf_ctx;

typedef struct s_printf_flags
{
	bool	hash;
	bool	dash;
	bool	zero;
	bool	point;
	bool	space;
	bool	plus;
	int		precision;
}	t_printf_flags;

typedef	void (*t_convert_fn)(t_printf_ctx *, t_printf_flags *);

void	ft_convert_c(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_s(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_p(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_d(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_i(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_u(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_xlower(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_xupper(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_f(t_printf_ctx *context, t_printf_flags *flags);
void	ft_convert_percent(t_printf_ctx *context, t_printf_flags *flags);
char	*ft_itoa_hex(long nb);
int		ft_print_arg(const char *str, t_printf_ctx *context, int i);
int		ft_print_regular(const char *s, t_printf_ctx *context);
bool	get_printf_flags(const char *arg, t_printf_flags *flags, int *i);

#endif
