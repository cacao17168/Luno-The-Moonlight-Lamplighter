CC = gcc
SRC = $(wildcard src/*/*.c third_party/*/*.c main.c)
OBJ = $(SRC:.c=.o)
CFLAGS = -std=c11 -D_GNU_SOURCE -I src -Wall -Wextra -g
SDL = $(shell pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf)
LIBS = $(SDL) -lm
NAME = luno

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) $(shell pkg-config --cflags sdl2 SDL2_image SDL2_ttf) -c $< -o $@

clean:
	rm -f $(OBJ) $(NAME)
