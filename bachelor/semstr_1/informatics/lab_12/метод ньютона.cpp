#include <iostream>
#include <clocale>
#include <cmath>

using namespace std;

double f(double x){
    return exp(x) - exp(-x) - 2;
}

double df(double x){
    return exp(x) + exp(-x);
}

double ddf(double x){
    return exp(x) - exp(-x);
}


double root(double a, double b){
    double x0, x1;
    double eps = 0.0001;
    int n = 0;
    if (f(a) * ddf(a) > 0)
        x0 = a;
    else if (f(b) * ddf(b) > 0)
        x0 = b;
    else
        x0 = (a + b)/2;

    cout << "Выбрано начальное приближение x0 = " << x0 << "\n";
    double x_current = x0;
    double x_next = 0.0;
    while (n < 1000){
        x_next = x_current - (f(x_current)/df(x_current));
        n++;
        cout << "Итерация №" << n << ": " << "x = " << x_current << endl;
        if (fabs(x_current - x_next) <= eps && fabs(f(x_next)) <= eps){
            cout << "Корень найден за " << n << " итераций.\n";
            return x_next;
        }
        x_current = x_next;
    }
    return x_next;
}

int main(){
    setlocale(LC_ALL, ".UTF8");
    double a = 0.0, b = 1.0;
    cout << root(a,b);
}