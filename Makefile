NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror -g

LIBFT_DIR = libft
GNL_DIR = gnl
MINILIBX_DIR = minilibx-linux

LIBFT = $(LIBFT_DIR)/libft.a
GNL = $(GNL_DIR)/get_next_line.a
MLX = $(MINILIBX_DIR)/libmlx.a
LDLIBS = -lXext -lX11 -lm

PARSER_SRCS = parse_scene.c parse_file.c parse_header.c parse_texture.c \
	parse_color.c parse_map.c parse_validate_map.c parse_utils.c parse_cleanup.c
SRCS = main.c window_settings.c utils.c init_player.c \
	$(addprefix parse/,$(PARSER_SRCS))
OBJS = $(SRCS:.c=.o)
HEADERS = cub3d.h parse/parse.h $(LIBFT_DIR)/libft.h \
	$(GNL_DIR)/get_next_line.h $(MINILIBX_DIR)/mlx.h

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(GNL) $(MLX)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LIBFT) $(GNL) $(MLX) $(LDLIBS) -o $@

%.o: %.c $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LIBFT): force
	$(MAKE) -C $(LIBFT_DIR)

$(GNL): force
	$(MAKE) -C $(GNL_DIR)

$(MLX): force
	$(MAKE) -C $(MINILIBX_DIR) -f Makefile.mk INC=/usr/include IFLAGS="$(CPPFLAGS)"

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(GNL_DIR) clean
	$(MAKE) -C $(MINILIBX_DIR) -f Makefile.mk clean
	$(RM) $(OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(GNL_DIR) fclean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

force:

.PHONY: all clean fclean re force
