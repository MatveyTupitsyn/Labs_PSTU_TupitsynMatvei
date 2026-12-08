#include <iostream>
#include <locale>
using namespace std;
  
int main(){
    setlocale(LC_ALL,".UTF8");
    int N;
    cout << "введите кол-во элементов в массиве: ";
    cin >> N;
    int *arr = new int[N];
    for (int i = 0; i < N; i++)
        cin >> arr[i];
    arr[0] = 0;
    for (int i = 1; i < N - 1;i++){
        if (arr[i] % 2 == 0){
            arr[i] = arr[i - 1] + arr[i + 1];
        }
    }
    arr[N - 1] = 0;
    for (int i = 0; i < N; i++)
        cout << arr[i] << ' ';
  
    delete[] arr;
    return 0;
}