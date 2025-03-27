NAME = philo

CC=cc
CFLAGS= -Wall -Wextra -Werror -g #TODO add Werror et ?? -I dans cflags
LDFLAGS = -I incs -I libft

LIBFT_DIR = libft/
SRC_DIR = src/
OBJ_DIR = obj/
LIBFT = $(LIBFT_DIR)libft.a
HEADER= incs/error.h incs/fdf.h

SRC = 

OBJ = $(SRC:.c=.o)

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))

ARGS = 

all: $(NAME)

$(NAME): $(HEADER) $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c  -o $@

$(OBJ_DIR):
	mkdir -p obj

$(LIBFT):
	make -sC libft -j

maps: all fclean clean run run2 re
