NAME := so_long

CC := gcc

CFLAGS := -Wall -Werror -Wextra -Iheaders/

SRC := code/*.c
GNL := gnl/*c
PRINTF := printf/
LIB := -Lmlx_linux -lmlx -Lprintf -lftprintf
X11_FLAGS := -L/usr/X11/lib -lXext -lX11 -ggdb3
MLX := mlx_linux/

.PHONY: all clean fclean re

all:
	make -C $(MLX)
	make -C $(PRINTF)
	$(CC) $(CFLAGS) $(SRC) $(GNL) $(LIB) $(X11_FLAGS) -o $(NAME)

clean:
	make clean -C $(MLX)
	make clean -C $(PRINTF)
	rm -rf $(wildcard *.o)

fclean: clean
	make fclean -C $(PRINTF)
	rm -rf $(NAME)

re: fclean all
