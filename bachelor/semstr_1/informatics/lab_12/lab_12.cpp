#include <iostream>
#include <cmath>
using namespace std;

double f(double x){
    double e = 2.71828;
    return exp(x) -  exp(-x) - 2;
    // return pow(e,x) - pow(e,x*-1) - 2;
}

double root(double a, double b){
    float eps = 0.0001;
    double c = (a + b)/2;
    while ((b - a) > eps && fabs(f(c)) > eps){
        c = (a + b)/2;

        if (fabs(f(c)) < eps){
            return c;
        }
        else if (f(a) * f(c) < 0)
            b = c;
        else
            a = c;
    }
    return (a + b)/2;
}

int main(){
    double a,b;
    cin >> a >> b;
    cout << root(a,b);
}