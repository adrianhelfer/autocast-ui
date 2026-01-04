OBJDIR ?= obj
BINDIR ?= bin

PREFIX ?= /usr/local

MACHINE := $(shell uname -m)

CPPFLAGS ?=

ifeq ($(MACHINE), x86_64)
CPPFLAGS := $(CPPFLAGS) -DDISPLAY_USE_TERM=1
endif

ifeq ($(MACHINE), aarch64)
CPPFLAGS := $(CPPFLAGS) -DDISPLAY_USE_SPI=1
endif

CPPFLAGS := $(CPPFLAGS) -Isrc -Ithirdparty/libgrapheme-3.0.0
CFLAGS ?= -flto -O2 -std=gnu23 -Wall -Wextra -Wpedantic
LDFLAGS ?= -flto -Lthirdparty/libgrapheme-3.0.0 -lgrapheme

OBJECTS := \
	src/main.o\
	src/display/display_term.o\
	src/display/display_spi.o\
	src/display/display.o\
	src/input.o\
	src/metadata.o\
	src/unicode_mapper.o\
	src/filter.o\
	src/scroll.o\

OBJECTS := $(addprefix $(OBJDIR)/, $(OBJECTS))

.PHONY: all
all:  $(BINDIR)/autocast-ui

$(BINDIR)/autocast-ui: thirdparty/libgrapheme-3.0.0/libgrapheme.a $(OBJECTS) 
	@mkdir -p $(dir $@)
	$(CC) -o $@ $(OBJECTS) $(LDFLAGS)

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -c -o $@ $<

thirdparty/libgrapheme-3.0.0/libgrapheme.a:
	$(MAKE) -C thirdparty/libgrapheme-3.0.0 all

.PHONY: install
install: $(BINDIR)/autocast-ui
	mkdir -p $(PREFIX)/bin
	install -m 644 $(BINDIR)/autocast-ui $(PREFIX)/bin

.PHONY: clean
clean:
	rm -rf $(OBJDIR)
	rm -rf $(BINDIR)
	$(MAKE) -C thirdparty/libgrapheme-3.0.0 clean

-include $(OBJECTS:.o=.d)