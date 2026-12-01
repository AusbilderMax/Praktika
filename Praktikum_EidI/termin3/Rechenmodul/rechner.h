#ifndef RECHNER_H
#define RECHNER_H
double addiere(double a, double b);
double subtrahiere(double a, double b);
double multipliziere(double a, double b);
double dividiere(double a, double b, int *fehler); // *fehler=1 bei Division durch 0
int fakultaet(int n);
#endif