NAME = philo

CC=cc
CFLAGS= -Wall -Wextra -I incs -g #TODO add Werror

SRC_DIR = src/
OBJ_DIR = obj/
HEADER= incs/philo.h

SRC = main.c \
	  parsing.c \
	  time_utils.c \
	  lib_utils.c \
	  init_data.c \
	  diner_threads.c \
	  monitor.c \
	  thread_func.c \
	  diner.c \
	  action.c \
	  error.c \
	  free.c \

OBJ = $(SRC:.c=.o)

OBJS = $(addprefix $(OBJ_DIR), $(OBJ))

ARGS = 5 2000 200 200 7

all: $(NAME)

$(NAME): $(HEADER) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)%.o : $(SRC_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c  -o $@


$(OBJ_DIR):
	mkdir -p obj

run: all
	./$(NAME) $(ARGS) 

run2: all
	valgrind --show-leak-kinds=all --leak-check=full ./$(NAME) $(ARGS)

run3: all
	valgrind --tool=helgrind ./$(NAME) $(ARGS)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all fclean clean run run2 run3 re
