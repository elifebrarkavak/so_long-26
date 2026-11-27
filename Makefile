CC = cc
NAME = so_long
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iminilibx-linux
LDFLAGS = -Lminilibx-linux
LDLIBS = -lmlx -lXext -lX11 -lm -lbsd
SRCS = main.c map_read.c map_validate.c path_check.c window.c graphics.c \
       movement.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS) minilibx-linux/libmlx.a
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS) $(LDLIBS)

minilibx-linux/libmlx.a:
	$(MAKE) -C minilibx-linux

clean:
	rm -f $(OBJS)
	$(MAKE) -C minilibx-linux clean

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

