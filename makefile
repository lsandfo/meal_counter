all: meal-counter

meal-counter: main.c
	cc main.c -Wall -Wextra -o meal-counter


test: main.c
	cc main.c -g -Wall -Wextra -DTESTS -o meal-counter-test
	rm ./testsave 2>/dev/null || true
	./meal-counter-test
	rm ./meal-counter-test ./testsave 2>/dev/null

clean:
	rm meal-counter || echo "Kein Binary zum entfernen gefunden"
	rm ./meal-counter-test ./testsave 2>/dev/null || echo "Keine Test Datein zum entfernen"

install: meal-counter
	cp meal-counter ~/.local/bin/meal-counter

