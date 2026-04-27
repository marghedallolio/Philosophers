# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mdalloli <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/25 14:02:11 by mdalloli          #+#    #+#              #
#    Updated: 2025/03/25 14:02:13 by mdalloli         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

.SILENT:

# Nome dell'eseguibile
NAME = philo

# Compilatore e flags di compilazione 
CC = cc
CFLAGS = -Werror -Wextra -Wall -pthread

# File sorgente e oggetti
SRC = main.c init.c routine.c utils.c parsing.c
OBJ = $(SRC:.c=.o)

# Regola principale: compila l'eseguibile
all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

# Regola per compilare i file .o
%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

# Pulizia dei file oggetto
clean:
	rm -f $(OBJ)

# Pulizia completa (incluso eseguibile)
fclean: clean
	rm -f $(NAME)

# Ricompilazione da zero
re: fclean all

.PHONY: all clean fclean re
