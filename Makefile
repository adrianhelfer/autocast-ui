OBJDIR ?= obj
BINDIR ?= bin

PREFIX ?= /usr/local

CPPFLAGS ?= -Isrc
CFLAGS ?= -flto -O2 -std=gnu23 -Wall -Wextra -Wpedantic
LDFLAGS ?= 

OBJECTS := \
	src/main.o

OBJECTS := $(addprefix $(OBJDIR)/, $(OBJECTS))

.PHONY: all
all: $(BINDIR)/autocast-ui

$(BINDIR)/autocast-ui: $(OBJECTS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

.PHONY: install
install: $(BINDIR)/autocast-ui
	mkdir -p $(PREFIX)/bin
	install -m 644 $(BINDIR)/autocast-ui $(PREFIX)/bin

.PHONY: clean
clean:
	rm -rf $(OBJDIR)
	rm -rf $(BINDIR)