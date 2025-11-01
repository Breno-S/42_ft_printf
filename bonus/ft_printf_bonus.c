/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brensant <brensant@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 15:23:20 by brensant          #+#    #+#             */
/*   Updated: 2025/08/12 12:05:01 by brensant         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <unistd.h>

#include "libft.h"
#include "placeholder_bonus.h"
#include "print_bonus.h"

static int	print_specifier(const t_placeholder *ph, va_list list, int *error)
{
	int	count;

	count = 0;
	if (ph->specifier == 'c')
		return (print_char(va_arg(list, int), ph));
	else if (ph->specifier == 's')
		return (print_str(va_arg(list, const char *), ph));
	else if (ph->specifier == 'd' || ph->specifier == 'i')
		return (print_decimal_int((long)va_arg(list, int), ph));
	else if (ph->specifier == 'u')
		return (print_decimal_uint((long)va_arg(list, unsigned int), ph));
	else if (ph->specifier == 'x' || ph->specifier == 'X')
		return (print_hexadecimal_int((long)va_arg(list, unsigned int), ph));
	else if (ph->specifier == 'p')
		return (print_pointer(va_arg(list, void *), ph));
	else if (ph->specifier == '%')
		return (write(1, "%", 1));
	else
		*error = 1;
	return (count);
}

static t_list	*generate_list(const char *format)
{
	t_list	*print_lst;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	print_lst = NULL;
	while (format[j])
	{
		if (format[j] == '%')
		{
			ft_lstadd_back(&print_lst, ft_lstnew(ft_substr(format, i, j - i)));
			ft_lstadd_back(&print_lst, ft_lstnew(get_ph(&format[++j])));
			j += get_ph_len(&format[j]);
			i = j--;
		}
		j++;
	}
	ft_lstadd_back(&print_lst, ft_lstnew(ft_substr(format, i, j - i)));
	return (print_lst);
}

static int	print_list(const t_list *print_lst, va_list list, int *error)
{
	t_list		*head;
	int			is_string_node;
	int			count;
	int			error_status;

	error_status = 0;
	is_string_node = 1;
	head = (t_list *)print_lst;
	count = 0;
	while (head)
	{
		if (is_string_node)
			count += write(1, head->content, ft_strlen(head->content));
		else
			count += print_specifier((t_placeholder *)head->content, list,
					error);
		head = head->next;
		is_string_node = !is_string_node;
	}
	if (error_status)
		return (-1);
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list		list;
	t_list		*print_lst;
	int			count;
	int			error_status;

	error_status = 0;
	if (!format)
		return (-1);
	va_start(list, format);
	print_lst = generate_list(format);
	count = print_list(print_lst, list, &error_status);
	ft_lstclear(&print_lst, free);
	if (error_status)
		return (-1);
	return (count);
}
