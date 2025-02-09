NAME = pipex

CC = cc
CFLAGS = -Wall -Wextra -Werror -I.

SRCS = pipex.c errors.c
UTILS = utils/free.c utils/split.c utils/utils.c utils/utils2.c
INC = pipex.h

OBJ = objs
OBJS = $(addprefix $(OBJ)/, $(SRCS:.c=.o) $(UTILS:.c=.o))

$(NAME): $(OBJ) $(OBJ)/utils $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJ):
	@mkdir -p $(OBJ)

$(OBJ)/utils:
	@mkdir -p $(OBJ)/utils

$(OBJ)/%.o: %.c | $(OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ)/utils/%.o: utils/%.c | $(OBJ)/utils
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
