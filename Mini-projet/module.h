#ifndef MODULE_H
#define MODULE_H

// Statistiques
double moyenne(double* data, int n);
double variance(double* data, int n);
double median(double* data, int n);

// Filtrage
void convolution(double* signal, int signal_len, double* kernel, int kernel_len, double* out);
void filtre_moyenneur(double* signal, int n, double* out, int window);

// Géométrie
double distance(double x1, double y1, double x2, double y2);
double angle(double x1, double y1, double x2, double y2);
double produit_scalaire(double x1, double y1, double x2, double y2);

#endif
