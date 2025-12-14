#include <math.h>
#include <stdlib.h>

// Statistiques 
double moyenne(double* data, int n) {
    double sum = 0;
    for(int i=0; i<n; i++) sum += data[i];
    return sum / n;
}

double variance(double* data, int n) {
    double avg = moyenne(data, n);
    double var = 0;
    for(int i=0; i<n; i++) var += (data[i] - avg)*(data[i]-avg);
    return var / n;
}

// Median
double median(double* data, int n) {
    double* tmp = malloc(n * sizeof(double));
    for(int i=0;i<n;i++) tmp[i]=data[i];
    // simple bubble sort
    for(int i=0;i<n-1;i++)
        for(int j=0;j<n-i-1;j++)
            if(tmp[j]>tmp[j+1]) { double t=tmp[j]; tmp[j]=tmp[j+1]; tmp[j+1]=t; }
    double med = (n%2==0) ? (tmp[n/2-1]+tmp[n/2])/2 : tmp[n/2];
    free(tmp);
    return med;
}

// Filtr
void convolution(double* signal, int signal_len, double* kernel, int kernel_len, double* out) {
    for(int i=0;i<signal_len;i++){
        out[i]=0;
        for(int j=0;j<kernel_len;j++){
            if(i-j>=0) out[i]+=signal[i-j]*kernel[j];
        }
    }
}

void filtre_moyenneur(double* signal, int n, double* out, int window) {
    for(int i=0;i<n;i++){
        double sum=0;
        int count=0;
        for(int j=i-window;j<=i+window;j++){
            if(j>=0 && j<n){ sum+=signal[j]; count++; }
        }
        out[i]=sum/count;
    }
}

// Géométrie 
double distance(double x1, double y1, double x2, double y2) {
    return sqrt((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1));
}

double angle(double x1, double y1, double x2, double y2) {
    return atan2(y2-y1, x2-x1);
}

double produit_scalaire(double x1, double y1, double x2, double y2) {
    return x1*x2 + y1*y2;
}
