#include <iostream>
#include <cmath>
using namespace std;

double f(double x){
    return exp(x) -  exp(-x) - 2;
}



double fi(double x){
    double h = 1e-6;
    return x -  (1/((f(x + h) - f(x - h))/(2.0 * h))) * f(x);
}

double root(double a, double b){
    if (f(a) * f(b) > 0)
        cout << "NO roots";
        return 67.67;
    double q, eps = 0.0001;
    if (fi(b) < 1 && fi(a) < 1)
        q = fi(b);
    int n = 0;
    double x1 = fi((a+b)/2);
    double x2 = fi(x1);
    while (fabs(x2 - x1) <= ((1 - q)/q) * eps){
        x1 = fi(x2);
        x2 = f(x1);
    }
    return x2;
}

int main(){
    cout << root(0,1.0);
}