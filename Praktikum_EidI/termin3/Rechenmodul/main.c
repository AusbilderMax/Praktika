#include <stdio.h>
#include <stdlib.h>
#include "rechner.h"
#include "../../hilfsfunktionen.h"

#define EINGABE_GROESSE 64

/* Liest eine Zeile. 1 = okay, -1 = zu lang, 0 = keine Eingabe. */
int leseZeile(char *eingabe, size_t groesse) {
    /* fgets liest die Eingabe in den Puffer. */
    if (fgets(eingabe, groesse, stdin) == NULL) {
        return 0;
    }

    /* Suche das Zeilenende, das Enter einfuegt. */
    for (int i = 0; eingabe[i] != '\0'; i++) {
        if (eingabe[i] == '\n') {
            return 1;
        }
    }

    /* Kein Zeilenende: Pruefe, ob noch Zeichen uebrig sind. */
    int c = getchar();
    if (c == EOF) {
        return ferror(stdin) ? 0 : 1;
    }

    /* Die Zeile war zu lang. Wirf den Rest weg. */
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    return ferror(stdin) ? 0 : -1;
}

int leseDouble(const char *aufforderung, double *wert) {
    char eingabe[EINGABE_GROESSE];

    /* Frage so lange, bis eine gueltige Kommazahl eingegeben wird. */
    while (1) {
        printf("%s", aufforderung);
        int status = leseZeile(eingabe, sizeof(eingabe));

        if (status == 0) {
            return 0;
        }
        if (status == -1) {
            printf("Eingabe zu lang. Bitte erneut eingeben.\n");
            continue;
        }

        char *ende;
        /* strtod wandelt den Text um; ende zeigt auf den Rest. */
        double zahl = strtod(eingabe, &ende);

        /* Wenn ende noch am Anfang steht, wurde keine Zahl gefunden. */
        if (ende == eingabe) {
            printf("Ungueltige Eingabe. Bitte erneut eingeben.\n");
            continue;
        }

        while (*ende == ' ' || *ende == '\t' ||
               *ende == '\r' || *ende == '\n') {
            ende++;
        }

        if (*ende != '\0') {
            printf("Ungueltige Eingabe. Bitte erneut eingeben.\n");
            continue;
        }

        /* Speichere die Zahl in der Variable des Aufrufers. */
        *wert = zahl;
        return 1;
    }
}

int leseGanzzahl(const char *aufforderung, int minWert, int maxWert,
                        int maxLaenge, int *wert) {
    /* Frage erneut, wenn die ganze Zahl ungueltig ist. */
    while (1) {
        printf("%s", aufforderung);
        int status = zahlEinlesen(minWert, maxWert, maxLaenge, wert);

        if (status == 0) {
            printf("Ungueltige Eingabe. Bitte erneut eingeben.\n");
            continue;
        }
        if (status == -1) {
            return 0;
        }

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
           "5: Fakultaet\n");

    /* Lies eine Auswahl zwischen 1 und 5. */
    if (!leseGanzzahl("Gewuenschte Operation: ", 1, 5, 1, &auswahl)) {
        return 1;
    }

    /* Fuehre die ausgewaehlte Rechnung aus. */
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
        if (!leseGanzzahl("Zahl fuer die Fakultaet (0 bis 12): ",
                         0, 12, 2, &zahlFakultaet)) {
            return 1;
        }

        printf("Ihr Ergebnis: %d! = %d\n",
               zahlFakultaet, fakultaet(zahlFakultaet));
        break;
    }
    }

    return 0;
}
