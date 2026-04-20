CC     = gcc
CFLAGS = -Wall -Wno-implicit-function-declaration

all: minicc

minicc.tab.c minicc.tab.h: minicc.y
	bison -d minicc.y -o minicc.tab.c

lex.yy.c: minicc.l minicc.tab.h
	flex -o lex.yy.c minicc.l

minicc: minicc.tab.c lex.yy.c symbol_table.c tac.c parsetree.c optimizer.c codegen.c
	$(CC) $(CFLAGS) -o minicc minicc.tab.c lex.yy.c symbol_table.c tac.c parsetree.c optimizer.c codegen.c

clean:
	rm -f minicc minicc.tab.c minicc.tab.h lex.yy.c *.o

.PHONY: all clean
