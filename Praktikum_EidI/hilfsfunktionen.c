#include <stdio.h>
#include "hilfsfunktionen.h"

int zahlUmwandeln(const char *eingabe, int minWert, int maxWert, int maxLaenge, int *ergebnis) {
    /* Macht aus einem Text eine ganze Zahl. */
    /* Erlaubt sind 1 bis 9 Ziffern und ein nichtnegativer Wertebereich. */
    if (!eingabe || !ergebnis || minWert > maxWert ||
        maxWert < 0 || maxLaenge < 1 || maxLaenge > 9) {
        return 0;
    }

    /* Zaehle die Ziffern und stoppe sofort, wenn es zu viele sind. */
    int laenge = 0;
    while (eingabe[laenge] >= '0' && eingabe[laenge] <= '9') {
        if (laenge == maxLaenge) {
            return 0;
        }
        laenge++;
    }

    /* Ohne Ziffer ist die Eingabe keine Zahl. */
    if (laenge == 0) {
        return 0;
    }

    /* Nach der Zahl sind nur das Ende oder ein Zeilenumbruch erlaubt. */
    int ende = laenge;
    if (eingabe[ende] == '\r') {
        ende++;
    }
    if (eingabe[ende] == '\n') {
        ende++;
    }
    if (eingabe[ende] != '\0') {
        return 0;
    }

    /* Rechne die Ziffern nacheinander zu einer Zahl zusammen. */
    int zahl = 0;
    for (int i = 0; i < laenge; i++) {
        int ziffer = eingabe[i] - '0';
        if (zahl > maxWert / 10 ||
            (zahl == maxWert / 10 && ziffer > maxWert % 10)) {
            return 0;
        }
        zahl = zahl * 10 + ziffer;
    }

    /* Pruefe noch, ob die Zahl mindestens minWert ist. */
    if (zahl < minWert) {
        return 0;
    }

    /* Erst bei gueltiger Eingabe wird das Ergebnis gespeichert. */
    *ergebnis = zahl;
    return 1;
}

int zahlEinlesen(int minWert, int maxWert, int maxLaenge, int *ergebnis) {
    /* Liest Text mit fgets ein und prueft ihn danach als ganze Zahl. */
    if (!ergebnis || minWert > maxWert || maxWert < 0 ||
        maxLaenge < 1 || maxLaenge > 9) {
        return 0;
    }

    char eingabe[12];
    /* Wenn fgets nichts lesen kann, ist keine Eingabe da. */
    if (fgets(eingabe, sizeof(eingabe), stdin) == NULL) {
        return -1;
    }

    /* Pruefe, ob Enter mitgelesen wurde. */
    int hatNewline = 0;
    for (int i = 0; eingabe[i] != '\0'; i++) {
        if (eingabe[i] == '\n') {
            hatNewline = 1;
            break;
        }
    }

    if (!hatNewline) {
        /* Ein Zeichen mehr bedeutet: Die Zeile war zu lang. */
        int c = getchar();
        if (c != EOF) {
            /* Wirf den Rest weg, damit er die naechste Eingabe nicht stoert. */
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
            return 0;
        }
        if (ferror(stdin)) {
            return -1;
        }
    }

    /* Nutze die andere Funktion fuer die eigentliche Umwandlung. */
    return zahlUmwandeln(eingabe, minWert, maxWert, maxLaenge, ergebnis);
}