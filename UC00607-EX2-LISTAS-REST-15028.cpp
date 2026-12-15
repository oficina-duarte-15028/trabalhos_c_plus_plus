#include <iostream>
#include <list>
#include <string>

using namespace std;

string escolherPrato() {
    int pedido;
    while (true) {
        cout << "\n--- EMENTA ---\n";
        cout << "1. Big Mac\n";
        cout << "2. Picanha\n";
        cout << "3. Pizza\n";
        cout << "4. Francesinha\n";
        cout << "5. Kebab\n";
        cout << "Escolha o numero do prato: ";
        cin >> pedido;

        switch (pedido) {
            case 1:
             return "Big Mac";
            case 2:
             return "Picanha";
            case 3:
             return "Pizza";
            case 4:
             return "Francesinha";
            case 5:
             return "Kebab";
            default:
                cout << "Opcao invalida! Tente novamente.\n";
        }
    }
}
void verPedidos(const list<string>& pedidos) {
    cout << "\n=== LISTA DE PEDIDOS PENDENTES ===\n";
    if (pedidos.empty()) {
        cout << "Nao existem pedidos pendentes de momento.\n";
    } else {
        int numero = 1;
        for (string prato : pedidos) {
            cout << numero << ". " << prato << "\n";
            numero++;
        }
    }
    cout << "==================================\n";
}

void pedidoSatisfeito (list<string>& pedidos) {
    if(list<string>pedidos){

    }
}


int main () {
    list<string> pedidos;

    int opcao;
    int pedido;
 
   while (opcao != 4) {
        cout << "\n--- MENU ---\n";
        cout << "1. Novo Pedido\n";
        cout << "2. Pedido Satisfeito (Cozinha)\n";
        cout << "3. Ver Lista de Pedidos\n";
        cout << "4. Sair\n";
        cout << "Opcao: ";
        cin >> opcao;

     
        switch (opcao) {


        case 1:
        escolherPrato();   
        break;
        case 2: 
        cout << ("Pratos prontos\n"); 
        break; 
        case 3:
        cout << ("Ver lista de pedidos\n");
        verPedidos(pedidos);        
        break;
        case 4:
        cout << ("Sair do programa...\n"); 
        break;
        default: 
        cout << ("Opcao invalida!\n");
        }
   }
    


    return 0;
}