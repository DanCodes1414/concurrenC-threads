NAME = codexion
CC = gcc
CFLAGS = -Wall -Werror -Wextra -pthread -g

SRC_PATH = src/
OBJ_PATH = obj/

SRC	= main.c init.c simulation.c time.c log.c monitor.c dongle_management.c

SRCS = $(addprefix $(SRC_PATH), $(SRC))
OBJ = $(SRC:.c=.o)
OBJS = $(addprefix $(OBJ_PATH), $(OBJ))
INCS = -I ./includes/

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_PATH)%.o: $(SRC_PATH)%.c | $(OBJ_PATH)
	$(CC) $(CFLAGS) -c $< -o $@ $(INCS)

$(OBJ_PATH):
	mkdir -p $(OBJ_PATH)

all: $(OBJ_PATH) $(NAME)

clean:
	rm -rf $(OBJ_PATH)

fclean: clean
	rm -f $(NAME)

lint:
	norminette

re: fclean all

.PHONY: all clean fclean re lint
