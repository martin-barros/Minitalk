/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabarros <mabarros@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 23:18:44 by mabarros          #+#    #+#             */
/*   Updated: 2025/08/12 21:41:41 by mabarros         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "talk.h"

int	pid_valid(char *str)
{
	int i;
	int	x;

	x = 0;
	while (str[x])
	{
		if (!ft_isdigit(str[x]))
			return (0);
		x++;
	}
	i = ft_atoi(str);
	if (i <= 0)
		return (0);
	return (1);
}

static void	error(char **bit_list)
{
	while (*bit_list)
	{
		free(*bit_list);
		bit_list++;
	}
}

static int	make_space(char **bit_list, int size)
{
	int	i;

	i = 0;
	while (size >= i)
	{
		bit_list[i] = malloc(9);
		if (!bit_list[i])
		{
			error(bit_list);
			return (0);
		}
		i++;
	}
	return (1);
}

void	message_2_bit(char *str, char ***bit_list)
{
	int	i;
	int x;

	i = 0;
	*bit_list = malloc(sizeof(char *) * (ft_strlen(str) + 1));
	if (!*bit_list)
		return ;
	if (!make_space(*bit_list, ft_strlen(str)))
	{
		free(*bit_list);
		return ;
	}
	while (str[i])
	{
		x = 7;
		while (x >= 0)
		{
			(*bit_list)[i][x] = ((str[i] & 1) + '0');
			str[i] >>= 1;
			x--;
		}
		(*bit_list)[i][8] = '\0';
		i++;
	}
	(*bit_list)[i] = NULL;
}

void	send_message(char **bit_list, int pid)
{
	int	i;
	int	x;

	i = 0;
	while (bit_list[i])
	{
		x = 0;
		while (bit_list[i][x])
		{
			if (bit_list[i][x] == '1')
				kill(pid, SIGUSR1);
			else
				kill(pid, SIGUSR2);
			usleep(1000);
			x++;
		}
		i++;
	}
	i = 0;
	while (bit_list[i])
	{
		free(bit_list[i]);
		i++;
	}
	free(bit_list);
}
