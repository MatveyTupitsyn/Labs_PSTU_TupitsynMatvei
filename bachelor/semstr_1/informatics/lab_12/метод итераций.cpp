#include <iostream>
#include <cmath>
#include <clocale>
using namespace std;

double f(double x){
    return exp(x) -  exp(-x) - 2;
}

double fi(double x){ //функция для итераций
    return logl(2 + exp(-x));
}

double root(double a, double b){
    if (f(a) * f(b) > 0){ //проверка на наличие корня
        cout << "NO roots" << endl;
        return 67.67;
    }
    double eps = 0.0001;
    int n = 0;
    double x1 = fi((a+b)/2); //взяли произвольный x0
    double x2 = fi(x1);
    while (fabs(x2 - x1) > eps && n < 1000){
        n++;
        cout << "Iteration №" << n << ": x = " << x2 << endl;
        x1 = x2;
        x2 = fi(x1);
    }
    return x2;
}

int main(){
    setlocale(LC_ALL, ".UTF8");
    cout << root(0.0,1.0);
}