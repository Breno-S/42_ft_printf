/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_char_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 16:14:05 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:48:19 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"

int	print_char(char c, const t_placeholder *ph)
{
	int		count;
	int		i;

	count = 0;
	i = 0;
	if (ph->flags & MINUS)
	{
		count += write(1, &c, 1);
		while (i++ < ph->width - 1)
			count += write(1, " ", 1);
	}
	else
	{
		while (i++ < ph->width - 1)
			count += write(1, " ", 1);
		count += write(1, &c, 1);
	}
	return (count);
}
