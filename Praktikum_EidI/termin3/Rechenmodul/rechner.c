// Addiert zwei Zahlen vom Typ double miteinander und gibt das Ergebnis als double zurück
double addiere(double a, double b) {
    return a + b;
}

// Subtrahiert zwei Zahlen vom Typ double miteinander und gibt das Ergebnis als double zurück
double subtrahiere(double a, double b) {
    return a - b;
}

// Multipliziert zwei Zahlen vom Typ double miteinander und gibt das Ergebnis als double zurück
double multipliziere(double a, double b) {
    return a * b;
}

// Dividiert zwei Zahlen vom Typ double miteinander und gibt das Ergebnis als double zurück
double dividiere(double a, double b, int *fehler) { // *fehler=1 bei Division durch 0
    if (b!=0) {
        return a / b;
    } else {
        *fehler = 1;
        return 0;
    }
}

// Bildet die Fakultät von der übergebenen int-Zahl und gibt das Ergebnis als int zurück
int fakultaet(int n) {
    int ergebnis = 1;
    for(int i = 1; i <= n; i++) {
        ergebnis = ergebnis * i;
    }
    return ergebnis;
}

// Bildet die Fakultät von der übergebenen int-Zahl rekursiv und gibt das Ergebnis als int zurück
int fakultaet_rekursiv(int n) {
    int ergebnis = 1;
    if (n>0)
    {
        ergebnis = n* fakultaet_rekursiv(n - 1);
    }
    return ergebnis;
}

// Gibt die Fibonacci-Folge von der übergebenen int-Zahl iterativ aus und gibt das Ergebnis als int zurück
int fibonacci_iterativ(int n) {
    int a = 0; // Summant 1
    int b = 1; // Summant 2
    if (n == 0)
    {
        return a;
    }
    else if (n==1)
    {
        return b;
    }
    else
    {
        int c = 0; // Zwischenspeicher von b
        for (int i = 2; i <= n; i++)
        {
            c = b;
            b = a + b;
            a = c;
        }
        return b;
    }
}

// Gibt die Fibonacci-Folge von der übergebenen int-Zahl rekursiv aus und gibt das Ergebnis als int zurück
int fibonacci_rekursiv(int n) {
    if (n == 0) {
        return 0;
    }
    else if (n == 1) {
        return 1;
    }
    else {
        return fibonacci_rekursiv(n - 1) + fibonacci_rekursiv(n - 2);
    }
}