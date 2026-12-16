#include <stdio.h>
#include <ctype.h>
#include "../../hilfsfunktionen.h"

int main(void) {
    char eingabeText[101];
    ZahlErgebnis eingabeZahl;
    eingabeZahl.intWert = 0;
    int fehler = 0;

    printf("Bitte gib den Text ein, den du verschluesseln moechtest: ");

    while ((fehler = zeileEinlesen(eingabeText, 101)) != 1) {
        if (fehler == -1) {
            printf("Der Text war zu lang (max. 100 Zeichen). Bitte erneut eingeben: ");
        } else {
            printf("Lesefehler. Bitte erneut eingeben: ");
        }
    }

    printf("Bitte ein, wie weit die Buchstaben verschoben werden sollen: ");

    while (!zahlEinlesen(ZAHL_INT, 1, 25, 2, &eingabeZahl)) {
        printf("Bitte gib eine ordentliche Zahl ein: ");
    }
    for (int i = 0; eingabeText[i] != '\0'; i++) {
        if (isalpha(eingabeText[i]) != 0) {
            if (isupper(eingabeText[i]) != 0) {
                if (eingabeText[i] + eingabeZahl.intWert > 90) {
                    eingabeText[i] = eingabeText[i] - 26 + eingabeZahl.intWert;
                } else {
                    eingabeText[i] = eingabeText[i] + eingabeZahl.intWert;
                }
            } else {
                if (eingabeText[i] + eingabeZahl.intWert > 122) {
                    eingabeText[i] = eingabeText[i] - 26 + eingabeZahl.intWert;
                } else {
                    eingabeText[i] = eingabeText[i] + eingabeZahl.intWert;
                }
            }

        }
    }

    printf("%s", eingabeText);

    return 0;
}
