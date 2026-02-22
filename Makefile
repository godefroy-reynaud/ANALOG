CC := g++
CFLAGS := -ansi -pedantic -Wall -Wextra -std=c++11

PROJDIR := .
BUILDDIR := $(PROJDIR)/build
INCLUDE := $(PROJDIR)/include
SRC := $(PROJDIR)/src
OUTPUT := analog

CFLAGS += -I $(INCLUDE)

SRCFILES := $(shell ls $(SRC))
OBJFILES := $(patsubst %.cpp, $(BUILDDIR)/%.o, $(SRCFILES))

ifndef prod
	CFLAGS += -g
endif
ifdef MAP
	CFLAGS += -D MAP
endif

.PHONY: all
all: $(BUILDDIR) $(OUTPUT)

$(BUILDDIR):
	mkdir $(BUILDDIR)

$(OUTPUT): $(OBJFILES)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILDDIR)/%.o: $(SRC)/%.cpp
	$(CC) $(CFLAGS) -o $@ -c $<

.PHONY: clean
clean:
	rm -f $(BUILDDIR)/*.o
	rm -rf $(BUILDDIR)
	rm -f $(OUTPUT)

.PHONY: help
help:
	@echo "Compilation simple : make"
	@echo "Compilation avec MAP : make map=1"
	@echo "Compilation sans -g  : make prod=1"
