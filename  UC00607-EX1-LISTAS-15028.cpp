#include <iostream>
#include <list>

using namespace std;

    int somarNumeros(int numero1, int numero2){
    list<int> lista = {};

        for(int i = numero1; i <= numero2; i++){
            lista.push_back(i);
        }
        int soma = 0;
        bool somar = true;

        for (int num : lista) {
            if(somar){
                soma = soma + num;
            }
            somar = !somar;
        }

        return soma;
    }

int main () {

    int n1, n2;

    cout << "Diz um numero: ";
    cin >> n1;
    cout << "Diz outro numero: ";
    cin >> n2;

    int soma = somarNumeros(n1, n2);

    cout << "A soma e: " << soma;

        return 0;
}
