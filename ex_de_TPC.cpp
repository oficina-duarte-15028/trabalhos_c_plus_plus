#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> numeros;
    int num;
    int soma = 0;
    int contador = 0;

    cout << "Se quiseres parar escreve 0";
    cout << "Escreve um numero : ";
    cin >> num;

    while (num != 0) {
        numeros.push_back(num);
        contador = contador + 1;

        cout << "Se quiseres parar escreve 0";
        cout << "Escreve outro numero : ";
        cin >> num;
    }

    for (int i = 0; i < contador; i++) {
        soma = soma + numeros[i];
    }

    cout << "A soma de todos os numeros e: " << soma << "\n";

    return 0;
}