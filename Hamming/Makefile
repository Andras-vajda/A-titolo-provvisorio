CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -Wshadow -Wconversion
PROGS = Knuth Hamming_DL ksubset_DL
.PHONY: all check clean
all: $(PROGS)
$(PROGS): %: C/%.c
	$(CC) $(CFLAGS) $< -o $@
check: all
	python3 verify.py
clean:
	$(RM) $(PROGS)
