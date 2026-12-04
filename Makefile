CC=gcc
CFLAGS=-Wall -Wextra -O1
all: triage
triage: triage.c
	$(CC) $(CFLAGS) -o triage triage.c
test: tests/stress_test.c triage.c
	$(CC) $(CFLAGS) -o stress tests/stress_test.c && ./stress
clean:
	rm -f triage stress
