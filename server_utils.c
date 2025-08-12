/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabarros <mabarros@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 23:18:49 by mabarros          #+#    #+#             */
/*   Updated: 2025/08/12 21:34:15 by mabarros         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "talk.h"

void	malloc_it(int c, t_info **info)
{
	(*info)->len = c;
	(*info)->string = malloc((*info)->len + 1);
	if (!(*info)->string)
		exit(-1);
}

void	add_letter(char d, t_info **info)
{
	if (d == '\0')
	{
		printf("%s", (*info)->string);
		exit(0);
	}
	(*info)->string[(*info)->letter_pos] = d;
	(*info)->letter_count = 8;
	(*info)->letter_pos++;
}