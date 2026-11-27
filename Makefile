CC = cc
NAME = so_long
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iminilibx-linux
LDFLAGS = -Lminilibx-linux
LDLIBS = -lmlx -lXext -lX11 -lm -lbsd

all: minilibx-linux/libmlx.a

minilibx-linux/libmlx.a:
	$(MAKE) -C minilibx-linux

clean:
	$(MAKE) -C minilibx-linux clean

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

