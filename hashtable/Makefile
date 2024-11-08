CC=gcc
CFLAGS=-Wall -std=c11 -pedantic
FILES=hashtable.c test_util.c

.PHONY: test marocc pepega clean

test: test.c $(FILES)
	$(CC) $(CFLAGS) -o $@ $^
	./test

marocc: test-marroc.c $(FILES)
	$(CC) $(CFLAGS) -o $@ $^
	./marocc

pepega: test-pepega.c $(FILES)
	$(CC) $(CFLAGS) -o $@ $^
	./pepega

clean:
	rm -f test marocc pepega
