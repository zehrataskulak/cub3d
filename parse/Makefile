NAME = parse_check
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = parse_scene.c parse_file.c parse_header.c parse_texture.c \
	parse_color.c parse_map.c parse_validate_map.c parse_utils.c parse_cleanup.c
OBJS = $(addprefix build/, $(SRCS:.c=.o)) build/parse_check.o
LIBFT = ../libft/libft.a
HEADERS = parse.h ../cub3d.h ../libft/libft.h

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT): force
	$(MAKE) -C ../libft

build/%.o: %.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build/parse_check.o: ../tests/parse_check.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

check: $(NAME)
	python3 ../tests/test_parse.py ./$(NAME)

clean:
	rm -rf build

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

force:

.PHONY: all check clean fclean re force
