/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_matrix.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 22:37:23 by kizuna            #+#    #+#             */
/*   Updated: 2026/12/15 22:37:23 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_printf.h"

static void	dynamic(t_stats *st, int width, int precision, int value)
{
	t_case	c;

	c.label = "[%+0*.*d][%#0*.*x][%#*.*o][%*.*s]";
	c.exp_ret = snprintf(c.exp, BUF_SIZE, c.label, width, precision, value,
			width, precision, (unsigned int)value,
			width, precision, (unsigned int)value, width, precision, "cat");
	cap_begin(&c);
	c.got_ret = ft_printf(c.label, width, precision, value,
			width, precision, (unsigned int)value,
			width, precision, (unsigned int)value, width, precision, "cat");
	cap_end(&c);
	report(st, &c);
}

static void	test_failed_write(t_stats *st)
{
	int	fd;
	int	result;

	fflush(stdout);
	fd = dup(1);
	if (fd < 0 || close(1) != 0)
		_exit(2);
	result = ft_printf("%d!", 42);
	if (dup2(fd, 1) < 0)
		_exit(2);
	close(fd);
	st->total++;
	if (result != -1)
		st->fail++;
}

static void	test_limits(t_stats *st)
{
	char	pair[2];

	pair[0] = 'a';
	pair[1] = 'b';
	check_str(st, "%.2s", pair);
	expect_str(st, "[    (n]", "[%6.2s]", NULL);
	expect_ptr(st, "[0x0   ]", "[%-6p]", NULL);
	check_int(st, "[%-4c]", 0);
	check_int(st, "[%+ .0d]", 0);
	check_uint(st, "[%#0.0X]", 0u);
	check_int(st, "%0160d", INT_MIN);
	st->total++;
	if (ft_printf("%") != -1 || ft_printf("%2147483648d", 0) != -1
		|| ft_printf("%*d", INT_MIN, 1) != -1)
		st->fail++;
	test_failed_write(st);
}

void	case_matrix(t_stats *st)
{
	int	width;
	int	precision;

	width = -12;
	while (width <= 12)
	{
		precision = -2;
		while (precision <= 11)
		{
			dynamic(st, width, precision, 0);
			dynamic(st, width, precision, 42);
			dynamic(st, width, precision, -1);
			dynamic(st, width, precision, INT_MIN);
			dynamic(st, width, precision, INT_MAX);
			precision++;
		}
		width++;
	}
	test_limits(st);
}
