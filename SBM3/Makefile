CC = cc
CFLAGS = -std=c11 -O3 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wvla

.PHONY: all check clean
all: sbm3 sbm3_test

sbm3: sbm3.c sbm3_cli.c sbm3.h
	$(CC) $(CFLAGS) sbm3.c sbm3_cli.c -o sbm3

sbm3_test: sbm3_test.c sbm3.c sbm3.h
	$(CC) $(CFLAGS) -DSBM3_TEST_HOOKS sbm3.c sbm3_test.c -o sbm3_test

check: all
	./sbm3_test
	python3 verify.py ./sbm3

clean:
	$(RM) sbm3 sbm3_test sbm3_sanitize sbm3_test_sanitize *.o
