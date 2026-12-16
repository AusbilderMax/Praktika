#include <stdio.h>
#include "rechner.h"
#include "../../hilfsfunktionen.h"
#include <time.h>

int leseDouble(const char *aufforderung, double *wert) {
    // Frage so lange, bis eine gueltige Kommazahl eingegeben wird.
    while (1) {
        printf("%s", aufforderung);
        ZahlErgebnis ergebnis;
        int status = zahlEinlesen(ZAHL_DOUBLE, -1000000, 1000000, 0, &ergebnis);

        if (status == 0) {
            printf("Ungueltige Eingabe. Bitte erneut eingeben.\n");
            continue;
        }
        if (status == -1) {
            return 0;
        }

        *wert = ergebnis.doubleWert;
        return 1;
    }
}

int leseGanzzahl(const char *aufforderung, int minWert, int maxWert, int maxLaenge, int *wert) {
    // Frage erneut, wenn die ganze Zahl ungueltig ist.
    while (1) {
        printf("%s", aufforderung);
        ZahlErgebnis ergebnis;
        int status = zahlEinlesen(ZAHL_INT, minWert, maxWert, maxLaenge,  &ergebnis);

        if (status == 0) {
            printf("Ungueltige Eingabe. Bitte erneut eingeben.\n");
            continue;
        }
        if (status == -1) {
            return 0;
        }

        *wert = ergebnis.intWert;
        return 1;
    }
}

int main(void) {
    int auswahl;
    double zahl1;
    double zahl2;
    double ergebnis;

    printf("Auswahl:\n"
           "1: Addition\n"
           "2: Subtraktion\n"
           "3: Multiplikation\n"
           "4: Division\n"
           "5: Fakultaet\n"
            "6: FakultaetRek\n"
            "7: Fibonacci\n"
            "8: FibonacciRek\n"
            "9: FibonacciVergleich\n");

    // Lies eine Auswahl zwischen 1 und 5.
    if (!leseGanzzahl("Gewuenschte Operation: ", 1, 9, 1, &auswahl)) {
        return 1;
    }

    // Fuehre die ausgewaehlte Rechnung aus.
    switch (auswahl) {
    case 1:
        if (!leseDouble("Erste Zahl: ", &zahl1) ||
            !leseDouble("Zweite Zahl: ", &zahl2)) {
            return 1;
        }
        ergebnis = addiere(zahl1, zahl2);
        printf("Ihr Ergebnis: %g + %g = %g\n", zahl1, zahl2, ergebnis);
        break;

    case 2:
        if (!leseDouble("Erste Zahl: ", &zahl1) ||
            !leseDouble("Zweite Zahl: ", &zahl2)) {
            return 1;
        }
        ergebnis = subtrahiere(zahl1, zahl2);
        printf("Ihr Ergebnis: %g - %g = %g\n", zahl1, zahl2, ergebnis);
        break;

    case 3:
        if (!leseDouble("Erste Zahl: ", &zahl1) ||
            !leseDouble("Zweite Zahl: ", &zahl2)) {
            return 1;
        }
        ergebnis = multipliziere(zahl1, zahl2);
        printf("Ihr Ergebnis: %g * %g = %g\n", zahl1, zahl2, ergebnis);
        break;

    case 4: {
        int fehler = 0;

        if (!leseDouble("Erste Zahl: ", &zahl1)) {
            return 1;
        }

        do {
            if (!leseDouble("Zweite Zahl (nicht 0): ", &zahl2)) {
                return 1;
            }
            if (zahl2 == 0) {
                printf("Division durch 0 ist nicht erlaubt.\n");
            }
        } while (zahl2 == 0);

        ergebnis = dividiere(zahl1, zahl2, &fehler);
        if (fehler) {
            printf("Division fehlgeschlagen.\n");
            return 1;
        }
        printf("Ihr Ergebnis: %g / %g = %g\n", zahl1, zahl2, ergebnis);
        break;
    }

    case 5: {
        int zahlFakultaet;
        if (!leseGanzzahl("Zahl fuer die Fakultaet (0 bis 12): ", 0, 12, 2, &zahlFakultaet)) {
            return 1;
        } // Überlauf ab Fakultät 13

        printf("Ihr Ergebnis: %d! = %d\n",
               zahlFakultaet, fakultaet(zahlFakultaet));
        break;
    }

    case 6: {
        int zahlFakultaetRek;
        if (!leseGanzzahl("Zahl fuer die Fakultaet (rekursiv) (0 bis 12): ", 0, 12, 2, &zahlFakultaetRek)) {
            return 1;
        }

        printf("Ihr Ergebnis: %d! = %d\n",
               zahlFakultaetRek, fakultaet_rekursiv(zahlFakultaetRek));
        break;
    }

    case 7: {
        int zahlFib;
        if (!leseGanzzahl("Zahl fuer die Fibonacci Folge (0 bis 40): ", 0, 40, 2, &zahlFib)) {
            return 1;
        }

        clock_t start = clock();
        printf("Ihr Ergebnis: F(%d)= %d\n",
               zahlFib, fibonacci_iterativ(zahlFib));

                clock_t ende = clock();
                double vergangene_zeit = (double)(ende - start) / CLOCKS_PER_SEC;
                printf("\nLaufzeit: %.4f Sekunden\n", vergangene_zeit);
        break;
    }

    case 8: {
        int zahlFibRek;
        if (!leseGanzzahl("Zahl fuer die Fibonacci Folge (rekursiv) (0 bis 40): ", 0, 40, 2, &zahlFibRek)) {
            return 1;
        }

        clock_t start = clock();
        printf("Ihr Ergebnis: F(%d)= %d\n",
               zahlFibRek, fibonacci_rekursiv(zahlFibRek));
                
                clock_t ende = clock();
                double vergangene_zeit = (double)(ende - start) / CLOCKS_PER_SEC;
                printf("\nLaufzeit: %.4f Sekunden\n", vergangene_zeit);
        break;
    }

    case 9: {
        for (int i = 1; i < 16; i++)
        {
            printf ("%d %d\n", fibonacci_iterativ(i), fibonacci_rekursiv(i));
        }
        break;
    }

    }

    return 0;
}