/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_flag.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 16:22:38 by kishino           #+#    #+#             */
/*   Updated: 2025/03/04 18:38:00 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

static const char	*read_flags(t_format *spec, const char *fmt)
{
	while (*fmt)
	{
		if (*fmt == '-')
			spec->left = 1;
		else if (*fmt == '0')
			spec->zero = 1;
		else if (*fmt == '+')
			spec->plus = 1;
		else if (*fmt == ' ')
			spec->space = 1;
		else if (*fmt == '#')
			spec->alternate = 1;
		else
			break ;
		fmt++;
	}
	return (fmt);
}

static const char	*field(t_output *out, int *value, const char *fmt)
{
	*value = 0;
	if (*fmt == '*')
	{
		*value = va_arg(out->args, int);
		return (fmt + 1);
	}
	while (*fmt >= '0' && *fmt <= '9')
	{
		if (*value > (INT_MAX - (*fmt - '0')) / 10)
			return (NULL);
		*value = *value * 10 + (*fmt - '0');
		fmt++;
	}
	return (fmt);
}

const char	*ft_parse(t_output *out, t_format *spec, const char *fmt)
{
	ft_memset(spec, 0, sizeof(*spec));
	fmt = read_flags(spec, fmt);
	fmt = field(out, &spec->width, fmt);
	if (!fmt || spec->width == INT_MIN)
		return (NULL);
	if (spec->width < 0)
	{
		spec->left = 1;
		spec->width = -spec->width;
	}
	spec->precision = -1;
	if (*fmt == '.')
		fmt = field(out, &spec->precision, fmt + 1);
	if (!fmt || !*fmt)
		return (NULL);
	spec->type = *fmt;
	return (fmt + 1);
}
