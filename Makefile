CC = gcc

CFLAGS = $(shell pkg-config --cflags lua-5.4) -I src -Wall -Wextra -O2
LIBS = $(shell pkg-config --libs lua-5.4)

TARGET = build/fetchit

SRC = src/main.c \
      src/dispatcher.c \
      src/util.c \
      src/modules/*.c

PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

CONFIG_DST = $(HOME)/.config/fetchit

all:
	@mkdir -p build
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET) $(LIBS)

install: all
	@echo "installing fetchit to $(DESTDIR)$(BINDIR)"
	@mkdir -p $(DESTDIR)$(BINDIR)
	@cp $(TARGET) $(DESTDIR)$(BINDIR)/fetchit
	
install-config:
	@echo "copying default config to $(CONFIG_DST)"
	@mkdir -p $(CONFIG_DST)
	@cp -rn config/* $(CONFIG_DST)/ || true

uninstall:
	rm -rf $(BINDIR)/fetchit

clean:
	rm -rf build
