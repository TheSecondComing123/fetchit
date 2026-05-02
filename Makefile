CC = gcc

CFLAGS = -I src -Wall -Wextra -O2
LIBS = -llua -lm -ldl

TARGET = build/fetchit

SRC = src/main.c \
      src/dispatcher.c \
      src/util.c \
      src/modules/*.c

PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

CONFIG_DST = $(shell echo ~$(SUDO_USER))/.config/fetchit

all:
	@mkdir -p build
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET) $(LIBS)

install: all
	@echo "installing fetchit to $(BINDIR)"
	@mkdir -p $(BINDIR)
	@cp $(TARGET) $(BINDIR)/fetchit
	
install-config:
	@echo "copying default config to $(CONFIG_DST)"
	@mkdir -p $(CONFIG_DST)
	@cp -rn config/* $(CONFIG_DST)/ || true

uninstall:
	rm -rf &(BINDIR)

run: all
	./$(TARGET)

run-dev: all
	./$(TARGET) -c ./config/fetchit/init.lua

clean:
	rm -rf build
