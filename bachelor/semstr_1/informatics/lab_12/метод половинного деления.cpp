#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;

double f(double x){
    return exp(x) - exp(-x) - 2;
}

double root(double a, double b){
    float eps = 0.0001; //заданная точность
    double c = (a + b)/2; //находим x0
    int step = 1;
    while ((b - a) > eps && fabs(f(c)) > eps){
        c = (a + b)/2;
        cout << "Шаг " << step++ << ": a = " << a << ", b = " << b << ", c = " << c << ", f(c) = " << f(c) << endl;
        if (fabs(f(c)) < eps){
            return c;
        }
        else if (f(a) * f(c) < 0) //если же нынешний x0 не подошел, выбираем другой отрезок, где точно есть корень
            b = c;
        else
            a = c;
    }
    return (a + b)/2;
}

int main(){
    setlocale(LC_ALL, ".UTF8");
    cout << "Корень: " << root(0.0, 1.0) << endl;
}
