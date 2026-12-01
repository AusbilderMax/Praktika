double addiere(double a, double b) {
    return a + b;
}
double subtrahiere(double a, double b) {
    return a - b;
}
double multipliziere(double a, double b) {
    return a * b;
}
double dividiere(double a, double b, int *fehler) { // *fehler=1 bei Division durch 0
    if (b!=0) {
        return a / b;
    } else {
        *fehler = 1;
        return 0;
    }
}
    int fakultaet(int n) {
        int ergebnis = 1;
        for(int i = 1; i <= n; i++) {
            ergebnis = ergebnis * i;
        }
        return ergebnis;
    }