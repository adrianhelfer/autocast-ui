OBJDIR ?= obj
BINDIR ?= bin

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

.PHONY: clean
clean:
	rm -rf $(OBJDIR)
	rm -rf $(BINDIR)