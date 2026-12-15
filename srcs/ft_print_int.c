/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_int.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 16:18:03 by kishino           #+#    #+#             */
/*   Updated: 2025/03/04 18:23:31 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/ft_printf.h"

static uintptr_t	read_value(t_output *out, t_format *spec, t_number *n)
{
	int	value;

	n->prefix = "";
	if (spec->type == 'p')
	{
		n->prefix = "0x";
		return ((uintptr_t)va_arg(out->args, void *));
	}
	if (spec->type != 'i' && spec->type != 'd')
		return (va_arg(out->args, unsigned int));
	value = va_arg(out->args, int);
	if (value < 0)
	{
		n->prefix = "-";
		return (0u - (unsigned int)value);
	}
	if (spec->plus)
		n->prefix = "+";
	else if (spec->space)
		n->prefix = " ";
	return ((unsigned int)value);
}

static void	digits(t_number *n, t_format *spec, uintptr_t value)
{
	const char	*alphabet;
	int			base;

	alphabet = "0123456789abcdef";
	if (spec->type == 'X')
		alphabet = "0123456789ABCDEF";
	base = 10;
	if (spec->type == 'p' || spec->type == 'x' || spec->type == 'X')
		base = 16;
	else if (spec->type == 'o')
		base = 8;
	n->length = 0;
	if (!value && (spec->precision != 0 || spec->type == 'p'))
	{
		*--n->digits = '0';
		n->length++;
	}
	while (value)
	{
		*--n->digits = alphabet[value % base];
		n->length++;
		value /= base;
	}
}

static void	alternate(t_number *n, t_format *spec, uintptr_t value)
{
	if (spec->type == 'x' && value)
		n->prefix = "0x";
	if (spec->type == 'X' && value)
		n->prefix = "0X";
	if (spec->type == 'o' && (value || !n->length)
		&& spec->precision <= n->length)
		n->prefix = "0";
}

static void	write_number(t_output *out, t_format *spec, t_number *n)
{
	int	spaces;
	int	prefix;

	prefix = ft_strlen(n->prefix);
	n->zeros = 0;
	if (spec->precision > n->length)
		n->zeros = spec->precision - n->length;
	if (n->zeros > INT_MAX - n->length - prefix - out->count)
	{
		out->count = -1;
		return ;
	}
	spaces = spec->width - prefix - n->length - n->zeros;
	if (!spec->left && spec->zero && spec->precision < 0 && spaces > 0)
	{
		n->zeros = spaces;
		spaces = 0;
	}
	if (!spec->left)
		ft_pad(out, spaces, ' ');
	ft_emit(out, n->prefix, prefix);
	ft_pad(out, n->zeros, '0');
	ft_emit(out, n->digits, n->length);
	if (spec->left)
		ft_pad(out, spaces, ' ');
}

void	ft_print_number(t_output *out, t_format *spec)
{
	t_number	n;
	uintptr_t	value;
	char		buffer[sizeof(uintptr_t) * CHAR_BIT];

	value = read_value(out, spec, &n);
	n.digits = buffer + sizeof(buffer);
	digits(&n, spec, value);
	if (spec->alternate)
		alternate(&n, spec, value);
	write_number(out, spec, &n);
}
