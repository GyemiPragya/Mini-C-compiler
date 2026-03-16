CC     = gcc
CFLAGS = -Wall -Wno-implicit-function-declaration

# All targets
all: minicc

# Step 1: Run Bison to generate minicc.tab.c and minicc.tab.h
minicc.tab.c minicc.tab.h: minicc.y
	bison -d minicc.y -o minicc.tab.c

# Step 2: Run Flex to generate lex.yy.c
lex.yy.c: minicc.l minicc.tab.h
	flex -o lex.yy.c minicc.l

# Step 3: Compile everything together
minicc: minicc.tab.c lex.yy.c symbol_table.c tac.c
	$(CC) $(CFLAGS) -o minicc minicc.tab.c lex.yy.c symbol_table.c tac.c

clean:
	rm -f minicc minicc.tab.c minicc.tab.h lex.yy.c *.o

.PHONY: all clean
