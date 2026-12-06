CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

all: feed_social

feed_social: main.c feed.c feed.h notificacoes.c notificacoes.h
	$(CC) $(CFLAGS) -o feed_social main.c feed.c notificacoes.c

# Biblioteca dinamica (para a Modalidade 2: Python + ctypes)
lib:
	$(CC) $(CFLAGS) -shared -fPIC -o libfeed.so feed.c notificacoes.c

run: feed_social
	./feed_social

clean:
	rm -f feed_social libfeed.so

.PHONY: all lib run clean
