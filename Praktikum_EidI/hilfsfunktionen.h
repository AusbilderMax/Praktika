/* int intEingabe(int minWert, int maxWert, int maxLaenge,  int sollAnsage) {
    if(sollAnsage == 1) {
            printf("Bitte gib eine Zahl mit maximal %d Stellen ein, welche zwischen einschließlich %d und %d liegt: ", maxLaenge, minWert, maxWert);
        }
    maxLaenge +=2;
    char eingabe[maxLaenge];
    int zahl;
    int a;

    do {
        a = 0;
        zahl = 0;

        // Strg+D Abfangen
        if (fgets(eingabe, maxLaenge, stdin) == NULL) {
            printf("\nDas sollst du nicht machen! Bitte gib eine echte Zahl ein.\n");
            
            // WICHTIG: Setzt den "End of File" Status zurück, 
            // damit fgets beim nächsten Mal wieder wartet.
            clearerr(stdin); 
            continue;
        }

        // 1. PUFFER REINIGEN
        int hatNewline = 0;
        for(int i = 0; i < maxLaenge; i++) {
            if(eingabe[i] == '\n') {
                hatNewline = 1;
                break;
            }
        }
        
        if (!hatNewline) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            a = 1; 
        }
        
        // 2. VALIDIERUNG
        for(int i = 0; eingabe[i] != '\n' && eingabe[i] != '\0'; i++) {
            if(eingabe[i] < '0' || eingabe[i] > '9') {
                a = 1;
                break; 
            }
        } // Keine Bustaben
        
        if(eingabe[0] == '\n') {
        a = 1;
        } // Kein Enter

        if(a == 1) { 
            for(int i = 0; i < maxLaenge; i++) {
                if(eingabe[i] == '\n') {
                    eingabe[i] = '\0';
                }
            } // \n entfernen damit kein Absatz bei printf kommt
            printf("Die eingelesene Eingabe \"%s\" ist keine gültige Eingabe. Bitte gib eine gültige Eingabe ein: ", eingabe);
            continue;
        }

        // 3. UMWANDLUNG
        for (int i = 0; eingabe[i] >= '0' && eingabe[i] <= '9'; i++) {
            zahl = (zahl * 10) + (eingabe[i] - '0');
        }

        if(maxWert < zahl) {
            printf("Deine Eingabe %d ist größer als der größte erlaubte Wert von %d.\nBitte gib eine Zahl im erlaubten Bereich an: ", zahl, maxWert);
            continue;
        } else if(minWert > zahl) {
            printf("Deine Eingabe %d ist kleiner als der kleinste erlaubte Wert von %d.\nBitte gib eine Zahl im erlaubten Bereich an: ", zahl, minWert);
            continue;
        }
        
        return zahl;

    } while (1);    
} */

#ifndef HILFSFUNKTIONEN_H
#define HILFSFUNKTIONEN_H

// Prüft den Text in 'eingabe' und wandelt ihn in einen int um.
// Erlaubt sind nur Ziffern (ein '\n' am Ende wird ignoriert).
// maxLaenge: maximale Anzahl Stellen (höchstens 9, damit nichts überläuft)
// Rückgabe: 1 = Umwandlung erfolgreich, 0 = ungültig
//           (*ergebnis wird nur bei Erfolg verändert)
int zahlUmwandeln(const char *eingabe, int minWert, int maxWert, int maxLaenge, int *ergebnis);

// Liest eine Zahl mit fgets ein und prüft sie mit zahlUmwandeln.
// Rückgabe: 1 = erfolgreich, 0 = ungültig, -1 = Eingabeende oder Lesefehler
int zahlEinlesen(int minWert, int maxWert, int maxLaenge, int *ergebnis);

#endif