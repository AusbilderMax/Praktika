#include <stdio.h>
#include "../../hilfsfunktionen.h"

enum menueEintraege {
    Minimum = 1,
    Maximum = 2,
    Mittel = 3,
    Notenverteilung = 4,
    Bubble_sort_und_binaere_suche = 5
};

double minimum(const double noten[], int n) {
    double min = noten[0];
    for (int i = 1; i <= n-1; i++) {
        if (noten[i] < min) {
            min = noten[i];
        }
    }
    return min;
}

double maximum(const double noten[], int n) {
    double max = noten[0];
    for (int i = 1; i <= n-1; i++) {
        if (noten[i] > max) {
            max = noten[i];
        }
    }
    return max;
}

double mittelwert(const double noten[], int n) {
   double mittel = 0;
    for (int i = 0; i <= n-1; i++) {
        mittel = mittel + noten[i];
    }
    return mittel / n;
}

void bubble_sort(double a[], int n) {
    for (int i = 0; i <= n-2; i++) {
        int getauscht = 0;
        for (int j = 0; j <= n-2-i; j++) {
           if (a[j] > a[j+1]) {
                double b = a[j];
                a[j] = a[j+1];
                a[j+1] = b;
                getauscht = 1;
           }
        }
        if (getauscht == 0) {
            break;
        }
    }
}

int binaere_suche(const double a[], int n, double gesucht) { // -1 steht für nicht gefunden
    int links = 0;
    int rechts = n -1;
    while (links <= rechts) {
        int mitte = (links + rechts) / 2;

        if (gesucht == a[mitte]) {
            return mitte;
        }

        if (a[mitte] < gesucht) {
            links = mitte + 1;
        }

        else {
            rechts = mitte- 1;
        }

    }
    return -1; // nicht gefunden
}

int main(void) {

    ZahlErgebnis ergebnis;

    printf("Bitte gib ein, wie viele Noten du einzugeben wuenscht: ");
    while (!zahlEinlesen(ZAHL_INT, 1, 100, 3, &ergebnis)) {
        printf("Bitte gib eine ordentliche Eingabe ein: ");
    }

    int notenAnzahl = ergebnis.intWert;

    double noten[notenAnzahl];

    printf("Gib jetzt %d Noten, mit maximal 2 Stellen nach dem Komma ein.\n", notenAnzahl);

    for (int i = 1; i <= notenAnzahl; i++) {

        printf("Bitte gib Note %d ein: ", i);
         while (!zahlEinlesen(ZAHL_DOUBLE, 1, 5, 4, &ergebnis)) {
             printf("Bitte gib eine ordentliche Eingabe ein: ");
         }

        noten[i-1] = ergebnis.doubleWert;

    }
    while (1) {

    printf("Sie haben folgende Moeglichkeiten:\n"
           "1: Beste Note\n"
           "2: Schlechteste Note\n"
           "3: Notenschnitt\n"
           "4: Notenverteilung\n"
           "5: Bubble-sort und binaere Suche\n"
           "6: Programm beenden\n"
           "Bitte waehlen sie aus, wie ihre eingegebenen Noten verarbeitet werden sollen: ");

    while (!zahlEinlesen(ZAHL_INT, 1, 6, 1, &ergebnis)) {
        printf("Bitte gib eine ordentliche Eingabe ein: ");
    }

        switch (ergebnis.intWert) {
            case Minimum: {
                printf("%.2f\n", minimum(noten, notenAnzahl));
                break;
            }
            case Maximum: {
                printf("%.2f\n", maximum(noten, notenAnzahl));
                break;
            }
            case Mittel: {
                printf("%.2f\n", mittelwert(noten, notenAnzahl));
                break;
            }
            case Notenverteilung: {
                int anzahl[5] = {0};
                char *labels[5] = {
                    "[1-1.5):   ",
                    "[1.5-2.5): ",
                    "[2.5-3.5): ",
                    "[3.5-4.5): ",
                    "[4.5-5]:   "
                };

                for (int i = 0; i < notenAnzahl; i++) {
                    if (noten[i] < 1.5)      anzahl[0]++;
                    else if (noten[i] < 2.5) anzahl[1]++;
                    else if (noten[i] < 3.5) anzahl[2]++;
                    else if (noten[i] < 4.5) anzahl[3]++;
                    else                     anzahl[4]++;
                }

                for (int b = 0; b < 5; b++) {
                    printf("%s", labels[b]);
                    for (int j = 0; j < anzahl[b]; j++) {
                        printf("*");
                    }
                    printf("\n");
                }
                break;
            }

            case Bubble_sort_und_binaere_suche: {
                bubble_sort(noten, notenAnzahl);

                ZahlErgebnis gesucht;
                int k;

                printf("Geben sie bitte die gesuchte Zahl ein: ");

                do {
                    while (!zahlEinlesen(ZAHL_DOUBLE, 1, 5, 4, &gesucht)) {
                        printf("Bitte gib eine ordentliche Eingabe ein: ");
                    }

                    // 1. Erst NACH dem Einlesen suchen
                    // 2. Klammern um (k = ...) setzen!
                    if ((k = binaere_suche(noten, notenAnzahl, gesucht.doubleWert)) == -1) {
                        printf("Die Zahl %.2f befindet sich nicht unter den Noten. Bitte gib eine andere Zahl ein: ", gesucht.doubleWert);
                    }
                } while (k == -1);

                printf("Die Zahl %.2f ist die %d beste Note und wurde an der Stelle %d gefunden.\n", gesucht.doubleWert, k + 1, k);

                break;
            }

            default: {
                return 0;
            }

        }
    }
}
