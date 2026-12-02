#include <stdio.h>
#include <stdlib.h>
#include "hilfsfunktionen.h"

int zeileEinlesen(char *eingabe, size_t groesse) {
    /* Der Puffer braucht Platz fuer mindestens ein Zeichen und das Ende-Zeichen. */
    if (!eingabe || groesse < 2) {
        return 0;
    }

    /* fgets liest eine Zeile, aber hoechstens groesse - 1 Zeichen. */
    if (fgets(eingabe, groesse, stdin) == NULL) {
        return 0;
    }

    /* Wenn ein Zeilenumbruch da ist, passt die ganze Eingabe in den Puffer. */
    for (size_t i = 0; eingabe[i] != '\0'; i++) {
        if (eingabe[i] == '\n') {
            return 1;
        }
    }

    /* Pruefe, ob die Eingabe direkt nach dem Puffer zu Ende ist. */
    int zeichen = getchar();
    if (zeichen == EOF || zeichen == '\n') {
        return 1;
    }

    /* Die Zeile war zu lang: Reste entfernen, damit sie nicht stoeren. */
    while (zeichen != '\n' && zeichen != EOF) {
        zeichen = getchar();
    }

    return -1;
}

int doubleUmwandeln(const char *eingabe, double *ergebnis) {
    /* Ohne Text oder Zielvariable kann die Umwandlung nicht funktionieren. */
    if (!eingabe || !ergebnis) {
        return 0;
    }

    char *ende;
    /* strtod macht aus dem Text eine Zahl. ende zeigt auf den ersten Rest. */
    double zahl = strtod(eingabe, &ende);

    /* Wenn ende noch am Anfang steht, wurde gar keine Zahl gefunden. */
    if (ende == eingabe) {
        return 0;
    }

    /* Leerzeichen nach der Zahl sind erlaubt und werden übersprungen. */
    while (*ende == ' ' || *ende == '\t' ||
           *ende == '\r' || *ende == '\n') {
        ende++;
    }

    /* Andere Zeichen nach der Zahl machen die Eingabe ungültig. */
    if (*ende != '\0') {
        return 0;
    }

    /* Erst jetzt speichern wir die Zahl und melden Erfolg. */
    *ergebnis = zahl;
    return 1;
}

int intUmwandeln(const char *eingabe, int minWert, int maxWert, int maxLaenge, int *ergebnis) {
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

int zahlEinlesen(ZahlTyp typ, int minWert, int maxWert, int maxLaenge,
                 ZahlErgebnis *ergebnis) {
    /* Ohne Speicherplatz fuer das Ergebnis oder mit einem unbekannten Typ abbrechen. */
    if (!ergebnis || (typ != ZAHL_INT && typ != ZAHL_DOUBLE)) {
        return 0;
    }

    /* Bereich und Stellenzahl gelten nur, wenn eine ganze Zahl gelesen wird. */
    if (typ == ZAHL_INT &&
        (minWert > maxWert || maxWert < 0 ||
         maxLaenge < 1 || maxLaenge > 9)) {
        return 0;
    }

    char eingabe[64];
    /* Erst den Text einlesen, danach entscheiden, wie er umgewandelt wird. */
    int status = zeileEinlesen(eingabe, sizeof(eingabe));
    if (status == 0) {
        return -1;
    }
    if (status == -1) {
        return 0;
    }

    /* Speichere das Ergebnis im passenden Teil der union. */
    if (typ == ZAHL_INT) {
        return intUmwandeln(eingabe, minWert, maxWert, maxLaenge,
                            &ergebnis->intWert);
    }

    return doubleUmwandeln(eingabe, &ergebnis->doubleWert);
}