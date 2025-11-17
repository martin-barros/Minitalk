# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: marvin <marvin@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/04 12:47:17 by mabarros          #+#    #+#              #
#    Updated: 2025/11/16 15:27:08 by marvin           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SERVER = server
CLIENT = client

CC = cc
CFLAGS = -Wall -Wextra -Werror -I. -I$(lib_dir) -I$(lib_dir)/ft_printf -I$(lib_dir)/get_next_line

lib_dir = Libft
link = -L$(lib_dir) -lft 

SERVER_SRC = server.c
SERVER_OBJS = $(SERVER_SRC:.c=.o)

CLIENT_SRC = client.c
CLIENT_OBJS = $(CLIENT_SRC:.c=.o)

all: $(SERVER) $(CLIENT)
	
$(SERVER): $(SERVER_OBJS)
	$(MAKE) -C $(lib_dir)
	$(CC) $(CFLAGS) $(SERVER_OBJS) $(link) -o $(SERVER)

$(CLIENT): $(CLIENT_OBJS)
	$(CC) $(CFLAGS) $(CLIENT_OBJS) $(link) -o $(CLIENT)

clean:
	@rm -rf $(SERVER_OBJS)
	@rm -rf $(CLIENT_OBJS)
	@$(MAKE) -C $(lib_dir) clean

fclean:	clean
	@rm -rf $(SERVER)
	@rm -rf $(CLIENT)
	@$(MAKE) -C $(lib_dir) fclean

re: fclean all