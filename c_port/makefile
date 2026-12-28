VERSION = 0.0.1

all: meal-counter

meal-counter: main.c
	cc main.c -DVERSION=\"$(VERSION)\" -Wall -Wextra -O2 -o meal-counter


test: main.c
	cc main.c -g -DVERSION=\"$(VERSION)-beta\" -Wall -Wextra -o meal-counter
clean:
	rm meal-counter

