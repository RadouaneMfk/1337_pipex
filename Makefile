NAME = pipex
CC = gcc
CFLAGS = -Werror -Wall -Wextra
LIB = lib/libft.a
RM = rm -rf

SRC = src/pipex.c src/pipex_utils.c
GNL = src_bonus/GNL/get_next_line_bonus.c src_bonus/GNL/get_next_line_utils_bonus.c
SRCS = src_bonus/pipex_bonus.c src_bonus/pipex_utils_bonus.c src_bonus/free_path.c src_bonus/parse_cmds.c

OBJ = $(SRC:.c=.o)
OBJS = $(SRCS:.c=.o)
OBJ_GNL = $(GNL:.c=.o)

all: $(NAME)

$(LIB):
	@make -C lib

$(NAME): $(OBJ) $(LIB)
	@$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(LIB)

bonus: $(OBJS) $(OBJ_GNL) $(LIB)
	@$(CC) $(CFLAGS) -o $(NAME) $(LIB) $(OBJS) $(OBJ_GNL)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@make clean -C lib
	@$(RM) $(OBJ) $(OBJS) $(OBJ_GNL)

fclean: clean
	@make fclean -C lib
	@$(RM) $(NAME)

re: fclean all

.PHONY: clean
