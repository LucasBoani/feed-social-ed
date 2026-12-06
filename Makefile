CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -g

all: feed_social

feed_social: main.c feed.c feed.h notificacoes.c notificacoes.h
	$(CC) $(CFLAGS) -o feed_social main.c feed.c notificacoes.c

# Biblioteca dinamica (Modalidade 2: Python + ctypes). Linux/macOS: libfeed.so
lib:
	$(CC) $(CFLAGS) -shared -fPIC -o libfeed.so feed.c notificacoes.c

# Sobe a interface web (precisa de: pip install flask)
run-web: lib
	python3 app.py

run: feed_social
	./feed_social

clean:
	rm -f feed_social libfeed.so

.PHONY: all lib run run-web clean
