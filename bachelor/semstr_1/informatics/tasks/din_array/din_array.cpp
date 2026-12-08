#include <iostream>
#include <random>
#include <windows.h>
using namespace std;
  
int main(){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
  
    //генератор случайных чисел
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100);
  
    int arr[6];
    int N;
    
    for (int i = 0; i < size(arr); i++){
        arr[i] = dist(gen);
        cout << arr[i] << ' ';
    }
    cout << endl;
    cout << "На сколько изменить массив?: ";
    cin >> N;
    if (N > 0)
    {
        int* arr_new = new int[size(arr) + N];
        for (int i = 0; i < size(arr); i++){
            arr_new[i] = arr[i];
            cout << arr_new[i] << ' ';
        }
        for (int i = 0; i < N; i++){
             arr_new[size(arr) + i] = dist(gen);
            cout << arr_new[size(arr) + i - 1] << ' ';
        }
        delete[] arr_new;
    }
    else if (N < 0){
        for (int i = 0; i < size(arr) + N; i++){
            cout << arr[i] << ' ';
        }
    }
    return 0;
}