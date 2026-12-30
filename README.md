# meal_counter - Essensgeld-Zähler
Ein kleines Projekt von mir, das in meinem Termux ausgeführt wird und 
die Tage, die unser Kurzer bei der Tagesmutter ist, zählt sowie die Gesamtkosten für das Essen berechnet.


## INFO
Die Rust-Version ist deprecated, die Version unter `c_port` wird diese bald ersetzen.
Aktuell gibt es Breaking Changes nur bei den Argumenten, da ich dort `getopt` nutze 
und das nur die Kurzformen kennt. Außerdem ist die Version-Flag in der C-Version klein (`-v`) und der Output des Tools etwas anders formuliert.

## Usage:
| Option | Usage |
| :--- | :--- |   
| none          | Tag inkrementieren |
| -a --add      | Tag manuell inkrementieren |
| -h --help     | Hilfe anzeigen |
| -m --minus    | Minus 1 Tag |
| -s --set x    | Auf Tag x setzen |
| -i --info     | Tage anzeigen |
| -r --reset    | Tage auf 0 zurücksetzen |
| -V --version  | Version anzeigen |

## Kosten-Info:
Die Kosten (`value`) sind fest auf 2,50 hartcodiert (siehe `lib.rs` => `PRICE`) und werden mit der gegebenen Tagesanzahl (`days`) multipliziert.

## Tageserhöhung
Ohne Argument wird der Tag bei Ausführung einmal täglich um einen Tag erhöht.
Möchte man den Tages-Counter dann nochmal verändern, muss dies per Argument geschehen.
Eine negative Anzahl von Tagen wird nicht gespeichert.
