CC=gcc
CFLAGS=-Iinclude -O2

SRC=src
DIST=dist

all: $(DIST)/bfc

$(DIST):
	mkdir -p $(DIST)

$(DIST)/bfc: $(SRC)/main.c $(SRC)/codegen.c | $(DIST)
	$(CC) $(CFLAGS) $(SRC)/main.c $(SRC)/codegen.c -o $(DIST)/bfc

clean:
	rm -rf dist build out.asm out.o
