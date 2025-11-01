/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 15:29:51 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:49:43 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"

int	get_num_width(long nbr, unsigned int base)
{
	int			width;

	if (nbr < 0)
		nbr *= -1;
	width = 1;
	while (nbr / base)
	{
		nbr /= base;
		width++;
	}
	return (width);
}

int	print_nbr_base(long nbr, const char *base)
{
	int	count;
	int	base_num;

	base_num = (int)ft_strlen(base);
	count = 0;
	if (nbr < 0)
		nbr = -nbr;
	if (nbr >= base_num)
	{
		count += print_nbr_base(nbr / base_num, base);
		return (count + print_nbr_base(nbr % base_num, base));
	}
	return (write(1, &base[nbr], 1));
}
