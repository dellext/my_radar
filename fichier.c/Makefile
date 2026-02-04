##
## EPITECH PROJECT, 2025
## piscine
## File description:
## Makefile
##


##
## EPITECH PROJECT, 2025
## my_radar
## File description:
## Makefile
##

NAME	=	my_radar

SRC	=	main.c \
		radar_loop.c \
		event.c	\
		parser.c \
		plane.c	\
		tower.c \
		collisions.c \
		usage.c	\
		utils.c	\
		background.c \

OBJ	=	$(SRC:.c=.o)

CC	=	epiclang

CFLAGS	=	-Iinclude -Wall -Wextra -Werror

LDFLAGS	=	-lcsfml-graphics -lcsfml-window -lcsfml-system -lm

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
