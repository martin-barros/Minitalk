/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   talk.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabarros <mabarros@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 22:06:09 by mabarros          #+#    #+#             */
/*   Updated: 2025/08/12 21:30:51 by mabarros         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TALK_H
# define TALK_H

# include <signal.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include "Libft/libft.h"

typedef struct s_strucT
{
	int		len;
	int		count;
	int		letter_pos;
	int		letter_count;
	char	*string;
}			t_info;

int		pid_valid(char *str);
void	message_2_bit(char *str, char ***bit_list);
void	send_message(char **bit_list, int pid);
void	signal_handler(int signum);
void	malloc_it(int c, t_info **info);
void	add_letter(char d, t_info **info);

#endif