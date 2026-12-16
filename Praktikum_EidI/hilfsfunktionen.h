#ifndef HILFSFUNKTIONEN_H
#define HILFSFUNKTIONEN_H

typedef enum {
    ZAHL_INT,
    ZAHL_DOUBLE
} ZahlTyp;

typedef union {
    int intWert;
    double doubleWert;
} ZahlErgebnis;

// Liest eine Zeile in den Puffer.
// Rückgabe: 1 = erfolgreich, 0 = keine Eingabe, -1 = Zeile zu lang
int zeileEinlesen(char *eingabe, int groesse);

// Prüft den Text in 'eingabe' und wandelt ihn in einen int um.
// Erlaubt sind nur Ziffern (ein '\n' am Ende wird ignoriert).
// maxLaenge: maximale Anzahl Stellen (höchstens 9, damit nichts überläuft)
// Rückgabe: 1 = Umwandlung erfolgreich, 0 = ungültig
//           (*ergebnis wird nur bei Erfolg verändert)
int intUmwandeln(char *eingabe, int minWert, int maxWert, int maxLaenge, int *ergebnis);

// Wandelt einen Text in eine double-Zahl um.
// Rückgabe: 1 = Umwandlung erfolgreich, 0 = ungültige Eingabe
int doubleUmwandeln(char *eingabe, double *ergebnis, double minWert, double maxWert);

// Liest je nach typ einen int oder double ein.
// Bei ZAHL_INT werden minWert, maxWert und maxLaenge verwendet.
// Rückgabe: 1 = erfolgreich, 0 = ungültig, -1 = Eingabeende oder Lesefehler
int zahlEinlesen(ZahlTyp typ, double minWert, double maxWert, int maxLaenge, ZahlErgebnis *ergebnis);

#endif