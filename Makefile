CC      ?= gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -pedantic -O2

TARGET  = equity_scorer
TEST    = test_equity

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): main.c equity.c equity.h
	$(CC) $(CFLAGS) main.c equity.c -o $@

$(TEST): tests/test_equity.c equity.c equity.h
	$(CC) $(CFLAGS) -I. tests/test_equity.c equity.c -o $@ -lm

run: $(TARGET)
	./$(TARGET)

test: $(TEST)
	./$(TEST)

clean:
	rm -f $(TARGET) $(TEST)
