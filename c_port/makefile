VERSION = 0.1.3

all: meal-counter

meal-counter: main.c
	cc main.c -DSAVE=\"$(HOME)/.meal_counter\" -DVERSION=\"$(VERSION)\" -Wall -Wextra -O2 -o meal-counter


test: main.c
	cc main.c -g -DVERSION=\"$(VERSION)-beta\" -Wall -Wextra -o meal-counter
clean:
	test -e ./meal-counter && rm meal-counter || true
	test -e ./.meal_counter && rm ./.meal_counter || true

install: meal-counter
	cp meal-counter $(HOME)/.local/bin/meal-counter

