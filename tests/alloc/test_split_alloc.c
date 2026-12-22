/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_split_alloc.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by kizuna            #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "test_split_alloc.h"

static t_alloc	*state(void)
{
	static t_alloc	st;

	return (&st);
}

void	*test_malloc(size_t size)
{
	t_alloc	*st;
	int		n;

	st = state();
	n = st->calls++;
	if (n == st->fail_at || n >= MAX_LIVE)
		return (NULL);
	st->live[n] = malloc(size);
	return (st->live[n]);
}

void	test_free(void *ptr)
{
	t_alloc	*st;
	int		i;

	st = state();
	i = 0;
	while (i < MAX_LIVE && st->live[i] != ptr)
		i++;
	if (!ptr)
		return ;
	if (i == MAX_LIVE)
	{
		st->bad_free++;
		return ;
	}
	st->live[i] = NULL;
	free(ptr);
}

/*
** "a bb ccc" needs four allocations: the array (0), then one per word.
*/
static int	check_failure(int fail_at)
{
	t_alloc	*st;
	char	**result;
	int		i;

	st = state();
	memset(st, 0, sizeof(*st));
	st->fail_at = fail_at;
	result = ft_split("a bb ccc", ' ');
	i = 0;
	while (i < MAX_LIVE && !st->live[i])
		i++;
	if (!result && !st->bad_free && i == MAX_LIVE
		&& st->calls == fail_at + 1)
		return (0);
	printf("FAIL ft_split with allocation %d failing\n", fail_at);
	return (1);
}

int	main(void)
{
	int	fail;
	int	n;

	fail = 0;
	n = 0;
	while (n < 4)
		fail += check_failure(n++);
	printf("ft_split allocation failures: %d/%d passed\n", n - fail, n);
	return (fail != 0);
}
