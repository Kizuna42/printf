/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 16:22:55 by kishino           #+#    #+#             */
/*   Updated: 2025/03/04 18:26:49 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

static int	is_number(char type)
{
	return (type == 'd' || type == 'i' || type == 'u' || type == 'p'
		|| type == 'x' || type == 'X' || type == 'o');
}

static const char	*convert(t_output *out, const char *fmt)
{
	t_format	spec;

	fmt = ft_parse(out, &spec, fmt);
	if (!fmt)
		out->count = -1;
	else if (spec.type == 's' || spec.type == 'c' || spec.type == '%')
		ft_print_text(out, &spec);
	else if (is_number(spec.type))
		ft_print_number(out, &spec);
	else
		out->count = -1;
	return (fmt);
}

int	ft_printf(const char *fmt, ...)
{
	t_output	out;
	const char	*start;

	if (!fmt)
		return (-1);
	out.count = 0;
	va_start(out.args, fmt);
	while (out.count >= 0 && *fmt)
	{
		start = fmt;
		while (*fmt && *fmt != '%')
			fmt++;
		ft_emit(&out, start, fmt - start);
		if (out.count >= 0 && *fmt)
			fmt = convert(&out, fmt + 1);
	}
	va_end(out.args);
	return (out.count);
}
