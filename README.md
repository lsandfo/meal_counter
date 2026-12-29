# meal_counter - Essensgeld Zähler
Ein kleines Projekt von mir, dass auf meinem Termux ausgeführt wird und 
die Tage, die unser kurzer bei der Tagesmutter ist, zählt und gesammtkosten für das Essen berechnet.


## INFO
Die Rust version ist depricated, die version unter c_port wird diese bald ersetzten.
Aktuell sind Breaking changes nur in den Argumenten, da ich dort getopt nutze 
und dass nur die kirz formen kennt. Außerdem ist die Version flag in der C Version klein `-v` und der Output des tools etwas anders formuliert.

## Usage:
| Option | Usage |
|- |- |   
| none          |   Tag Incrementieren          |
| -a --add      |   Tag manuell Incrementieren  |
| -h --help     |   help    |
| -m --minus    |   Minus 1 Tag |
| -s --set x    |   Auf Tag x setzen    |
| -i --info     |   Tage anzeigen   |
| -r --reset    |   Tage auf 0 zurück setzen    |
| -V --version  |   Version anzeigen |

## Kosten Info:
Die Kosten (value) sind Hard auf 2.50 Codiert (Siehe Lib.rs => PRICE) und werden mit der gegebenen Tagesanzahl (days) multiplizert.

## Tag erhöhung
Ohne Argument, wird der Tag bei ausführung einmal täglich um einen Tag erhöht.
Möchte man den Tag Counter dann nochmal verändern, muss dies per Argument geschehen.
Eine negativ anzahl von Tagen wird nicht gespeichert.
