/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_libft.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by kizuna            #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_printf.h"

static void	check_owned(t_stats *st, const char *label, char *got,
			const char *exp)
{
	st->total++;
	if (!got || strcmp(got, exp) != 0)
	{
		st->fail++;
		printf("FAIL %s: expected [%s]\n", label, exp);
	}
	free(got);
}

static void	check_true(t_stats *st, const char *label, int ok)
{
	st->total++;
	if (ok)
		return ;
	st->fail++;
	printf("FAIL %s\n", label);
}

static void	test_strchr(t_stats *st)
{
	const char	*s;

	s = "abc";
	check_true(st, "ft_strchr first", ft_strchr(s, 'a') == s);
	check_true(st, "ft_strchr last", ft_strchr(s, 'c') == s + 2);
	check_true(st, "ft_strchr NUL", ft_strchr(s, '\0') == s + 3);
	check_true(st, "ft_strchr missing", ft_strchr(s, 'x') == NULL);
}

/*
** The buffers have no NUL, so AddressSanitizer reports any read past them.
*/
static void	test_bounds(t_stats *st)
{
	char	a[3];
	char	b[3];

	memcpy(a, "abc", 3);
	memcpy(b, "abc", 3);
	check_true(st, "ft_strncmp bound", ft_strncmp(a, b, 3) == 0);
	check_true(st, "ft_strncmp differs", ft_strncmp(a, "abd", 3) < 0);
	check_true(st, "ft_strnstr missing", ft_strnstr(a, "x", 3) == NULL);
	check_true(st, "ft_strnstr cut", ft_strnstr(a, "bcd", 3) == NULL);
	check_true(st, "ft_strnstr found", ft_strnstr(a, "bc", 3) == a + 1);
}

void	case_libft(t_stats *st)
{
	test_strchr(st);
	check_owned(st, "ft_strtrim none", ft_strtrim("abc", "x"), "abc");
	check_owned(st, "ft_strtrim both", ft_strtrim("xxhixx", "x"), "hi");
	check_owned(st, "ft_strtrim set", ft_strtrim("yxhixy", "xy"), "hi");
	check_owned(st, "ft_strtrim all", ft_strtrim("xxx", "x"), "");
	check_owned(st, "ft_substr max", ft_substr("hello", 1, SIZE_MAX), "ello");
	check_owned(st, "ft_substr part", ft_substr("hello", 1, 3), "ell");
	check_owned(st, "ft_substr end", ft_substr("hello", 5, 1), "");
	test_bounds(st);
}
