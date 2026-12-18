# Makefile for the AHM-C compiler (Linux, or MinGW with mingw32-make)

CC     = gcc
CFLAGS = -std=c99 -Wall
FLEX   = flex
BISON  = bison
SRC    = src
OBJS   = $(SRC)/main.c $(SRC)/ast.c $(SRC)/symtab.c $(SRC)/semantic.c \
         $(SRC)/ir.c $(SRC)/optimizer.c $(SRC)/codegen.c \
         $(SRC)/parser.tab.c $(SRC)/lex.yy.c

ahmc: $(OBJS)
	$(CC) $(CFLAGS) -o ahmc $(OBJS)

$(SRC)/parser.tab.c $(SRC)/parser.tab.h: $(SRC)/parser.y
	cd $(SRC) && $(BISON) -d parser.y

$(SRC)/lex.yy.c: $(SRC)/lexer.l $(SRC)/parser.tab.h
	cd $(SRC) && $(FLEX) lexer.l

test: ahmc
	./run_tests.sh

clean:
	rm -f ahmc ahmc.exe tests/*.s tests/*.exe tests/*.out
