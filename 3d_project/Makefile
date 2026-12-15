NAME		:= Game

CFLAGS		:= -Wextra -Wall -Werror -Wunreachable-code -g3 -O0

LIBMLX		:= ./lib/MLX42
LIBFT_DIR 	:= ./lib/libft
LIBFT 		:= $(LIBFT_DIR)/libft.a

HEADERS		:= -I ./include \
				-I $(LIBMLX)/include \
				-I $(LIBFT_DIR)

LIBS		:= $(LIBMLX)/build/libmlx42.a \
				$(LIBFT) -ldl -lglfw -pthread -lm

SRCS		:= $(shell find ./src -iname "*.c")

OBJS		:= ${SRCS:.c=.o}

all: libmlx libft $(NAME)

libmlx:
	@cmake $(LIBMLX) -B $(LIBMLX)/build && make -C $(LIBMLX)/build -j4

libft:
	@make -C $(LIBFT_DIR)

$(NAME): $(OBJS)
	@$(CC) $(OBJS) $(LIBS) -o $(NAME)

$(LIBFT):
	@make -C $(LIBFT_DIR)

%.o: %.c
	@$(CC) $(CFLAGS) -o $@ -c $< $(HEADERS) && printf "Compiling: $(notdir $<)\n"

clean:
	@rm -rf $(OBJS)
	@make -C $(LIBFT_DIR) clean

fclean: clean
	@rm -rf $(NAME)
	@make -C $(LIBFT_DIR) fclean
	@rm -rf $(LIBMLX)/build

re: fclean all

.PHONY: all clean fclean re libmlx libft