CC = gcc
CFLAGS = -Wall -Wextra -g -Og -lm
LDFLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf

# Recherche tous les fichiers .c dans le dossier courant
SRCS := $(wildcard *.c)

TARGETS := $(SRCS:.c=)

.PHONY: all clean

all: $(TARGETS)

$(TARGETS):
	$(CC) $(CFLAGS) -o $@ $@.c $(LDFLAGS)

clean:
	rm -f $(TARGETS)
