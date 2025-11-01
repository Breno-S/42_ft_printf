/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_pointer_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 14:02:53 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 11:49:31 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "placeholder_bonus.h"
#include "utils_bonus.h"

static int	get_ptr_length_to_print(const void *ptr, const t_placeholder *ph)
{
	unsigned long	ptr_num;
	int				ptr_width;

	if (ptr == NULL)
		return (5);
	ptr_num = (unsigned long)ptr;
	ptr_width = 1;
	while (ptr_num / 16)
	{
		ptr_num /= 16;
		ptr_width++;
	}
	if (ph->precision > ptr_width)
		return (ph->precision + 2);
	else
		return (ptr_width + 2);
}

static void	print_margin(const void *ptr, int *count, const t_placeholder *ph)
{
	int		i;
	int		ptr_final_len;

	ptr_final_len = get_ptr_length_to_print(ptr, ph);
	i = 0;
	while (i++ < ph->width - ptr_final_len)
		*count += write(1, " ", 1);
}

static int	print_mem_hex(unsigned long addr)
{
	int		count;
	char	*base;

	count = 0;
	base = "0123456789abcdef";
	if (addr >= 16)
	{
		count += print_mem_hex(addr / 16);
		return (count + print_mem_hex(addr % 16));
	}
	return (write(1, &base[addr], 1));
}

static void	print_padding_and_ptr(const void *ptr, int *count,
	const t_placeholder *ph)
{
	unsigned long	ptr_num;
	int				ptr_width;

	if (ptr == NULL)
		*count += write(1, "(nil)", 5);
	else
	{
		ptr_num = (unsigned long)ptr;
		ptr_width = 1;
		while (ptr_num / 16)
		{
			ptr_num /= 16;
			ptr_width++;
		}
		*count += write(1, "0x", 2);
		while ((ph->precision > ptr_width++))
			*count += write(1, "0", 1);
		*count += print_mem_hex((unsigned long)ptr);
	}
}

int	print_pointer(const void *ptr, const t_placeholder *ph)
{
	int		count;

	count = 0;
	if (ph->flags & MINUS)
	{
		print_padding_and_ptr(ptr, &count, ph);
		print_margin(ptr, &count, ph);
	}
	else
	{
		print_margin(ptr, &count, ph);
		print_padding_and_ptr(ptr, &count, ph);
	}
	return (count);
}
