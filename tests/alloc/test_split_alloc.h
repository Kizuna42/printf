/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_split_alloc.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 00:00:00 by kizuna            #+#    #+#             */
/*   Updated: 2026/12/22 00:00:00 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TEST_SPLIT_ALLOC_H
# define TEST_SPLIT_ALLOC_H

# include <stdio.h>
# include <string.h>
# include "libft.h"

# define MAX_LIVE 16

/*
** ft_split and ft_substr are built with malloc/free renamed to these two,
** so a chosen allocation can fail and every free can be checked.
*/
typedef struct s_alloc
{
	void	*live[MAX_LIVE];
	int		calls;
	int		fail_at;
	int		bad_free;
}	t_alloc;

void	*test_malloc(size_t size);
void	test_free(void *ptr);

#endif
