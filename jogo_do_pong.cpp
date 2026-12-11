#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

using namespace std;

// Dimensões compactas originais
const int LARGURA = 40;
const int ALTURA = 20;

// Códigos de cores da consola do Windows
const int COR_PAREDE = 11;     // Ciano brilhante
const int COR_BOLA = 14;       // Amarelo brilhante
const int COR_JOGADOR = 10;    // Verde brilhante
const int COR_COMPUTADOR = 12; // Vermelho brilhante
const int COR_REDE = 8;        // Cinzento escuro
const int COR_TEXTO = 15;      // Branco brilhante

// Posições e pontuação
int bolaX, bolaY;
int dirX, dirY;
int raqueteJogadorY, raqueteComputadorY;
int pontosJogador = 0, pontosComputador = 0;
bool jogoAtivo = true;

// Configurações e Dificuldade
const int TAM_RAQUETE = 4;
int contadorIA = 0;
int atrasoIA = 2;       // Define a dificuldade (maior = mais fácil)
int velocidadeJogo = 50;

void mudarCor(int cor) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), cor);
}

void esconderCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void resetarCursor() {
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void mostrarMenu() {
    system("cls");
    mudarCor(COR_PAREDE);
    cout << "========================================" << endl;
    mudarCor(COR_BOLA);
    cout << "             P O N G   C++              " << endl;
    mudarCor(COR_PAREDE);
    cout << "========================================" << endl << endl;

    mudarCor(COR_TEXTO);
    cout << "Escolhe a dificuldade do Computador:" << endl << endl;

    mudarCor(COR_JOGADOR);
    cout << "  [1] Facil   (Computador lento)" << endl;
    mudarCor(COR_BOLA);
    cout << "  [2] Medio   (Equilibrado)" << endl;
    mudarCor(COR_COMPUTADOR);
    cout << "  [3] Dificil (Reflexos rapidos)" << endl << endl;


    mudarCor(COR_REDE);
    cout << "  [4] Sair" << endl << endl;
    mudarCor(COR_TEXTO);
    cout << "Controlos em jogo: 'W' (Cima) | 'S' (Baixo) | 'X' (Menu)" << endl;

    char escolha = 0;
    while (escolha < '1' || escolha > '4') {
        if (_kbhit()) {
            escolha = _getch();
        }
    }

    if (escolha == '1') {
        atrasoIA = 3;
        velocidadeJogo = 55;
        jogoAtivo = true;
    } else if (escolha == '2') {
        atrasoIA = 2;
        velocidadeJogo = 50;
        jogoAtivo = true;
    } else if (escolha == '3') {
        atrasoIA = 1;
        velocidadeJogo = 40;
        jogoAtivo = true;
    } else if (escolha == '4') {
        exit(0);
    }
}

void iniciarBola() {
    bolaX = LARGURA / 2;
    bolaY = ALTURA / 2;
    dirX = (rand() % 2 == 0) ? 1 : -1;
    dirY = (rand() % 2 == 0) ? 1 : -1;
}

void iniciarJogo() {
    srand(time(0));
    pontosJogador = 0;
    pontosComputador = 0;
    raqueteJogadorY = ALTURA / 2 - TAM_RAQUETE / 2;
    raqueteComputadorY = ALTURA / 2 - TAM_RAQUETE / 2;
    iniciarBola();
}

void desenhar() {
    resetarCursor();
    string nome;
    cout << "qual o teu nome: ";
    cin >> nome;



    // Parede superior
    mudarCor(COR_PAREDE);
    for (int i = 0; i < LARGURA + 2; i++) cout << "#";
    cout << endl;

    // Área de jogo
    for (int y = 0; y < ALTURA; y++) {
        for (int x = 0; x < LARGURA; x++) {
            if (x == 0) {
                mudarCor(COR_PAREDE);
                cout << "#";
            }

            if (x == bolaX && y == bolaY) {
                mudarCor(COR_BOLA);
                cout << "O";
            } else if (x == 1 && y >= raqueteJogadorY && y < raqueteJogadorY + TAM_RAQUETE) {
                mudarCor(COR_JOGADOR);
                cout << "|";
            } else if (x == LARGURA - 2 && y >= raqueteComputadorY && y < raqueteComputadorY + TAM_RAQUETE) {
                mudarCor(COR_COMPUTADOR);
                cout << "|";
            } else if (x == LARGURA / 2) {
                mudarCor(COR_REDE);
                cout << ".";
            } else {
                cout << " ";
            }

            if (x == LARGURA - 1) {
                mudarCor(COR_PAREDE);
                cout << "#";
            }
        }
        cout << endl;
    }

    // Parede inferior
    mudarCor(COR_PAREDE);
    for (int i = 0; i < LARGURA + 2; i++) cout << "#";
    cout << endl;

    // Placar colorido
    mudarCor(COR_JOGADOR);
    cout << nome << "(W/S): " << pontosJogador;
    mudarCor(COR_TEXTO);
    cout << "  |  ";
    mudarCor(COR_COMPUTADOR);
    cout << "Computador: " << pontosComputador << "   " << endl;

    mudarCor(COR_TEXTO);
    cout << "Prime 'X' para voltar ao menu." << endl;
}

void lerInput() {
    if (_kbhit()) {
        char tecla = _getch();
        if ((tecla == 'w' || tecla == 'W') && raqueteJogadorY > 0) raqueteJogadorY--;
        if ((tecla == 's' || tecla == 'S') && raqueteJogadorY < ALTURA - TAM_RAQUETE) raqueteJogadorY++;
        if (tecla == 'x' || tecla == 'X') jogoAtivo = false;
    }
}

void atualizarIA() {
    contadorIA++;
    if (contadorIA % atrasoIA == 0) {
        int centroRaquete = raqueteComputadorY + (TAM_RAQUETE / 2);

        if (dirX > 0) {
            if (centroRaquete < bolaY && raqueteComputadorY < ALTURA - TAM_RAQUETE) {
                raqueteComputadorY++;
            } else if (centroRaquete > bolaY && raqueteComputadorY > 0) {
                raqueteComputadorY--;
            }
        }
    }
}

void atualizarLogica() {
    bolaX += dirX;
    bolaY += dirY;

    // Colisão com teto e chão
    if (bolaY <= 0 || bolaY >= ALTURA - 1) {
        dirY = -dirY;
    }

    // Colisão com a tua raquete (Esquerda)
    if (bolaX == 2 && bolaY >= raqueteJogadorY && bolaY < raqueteJogadorY + TAM_RAQUETE) {
        dirX = -dirX;
    }

    // Colisão com a raquete do Computador (Direita)
    if (bolaX == LARGURA - 3 && bolaY >= raqueteComputadorY && bolaY < raqueteComputadorY + TAM_RAQUETE) {
        dirX = -dirX;
    }

    // Pontuação
    if (bolaX <= 0) {
        pontosComputador++;
        iniciarBola();
    } else if (bolaX >= LARGURA - 1) {
        pontosJogador++;
        iniciarBola();
    }
}

int main() {
    esconderCursor();

    while (true) {
        mostrarMenu();
        system("cls");
        iniciarJogo();

        while (jogoAtivo) {
            desenhar();
            lerInput();
            atualizarIA();
            atualizarLogica();
            Sleep(velocidadeJogo);
        }
    }

    mudarCor(COR_TEXTO);
    return 0;
}
/*#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

using namespace std;

// Dimensões compactas originais
const int LARGURA = 40;
const int ALTURA = 20;

// Códigos de cores da consola do Windows
const int COR_PAREDE = 11;     // Ciano brilhante
const int COR_BOLA = 14;       // Amarelo brilhante
const int COR_JOGADOR = 10;    // Verde brilhante
const int COR_COMPUTADOR = 12; // Vermelho brilhante
const int COR_REDE = 8;        // Cinzento escuro
const int COR_TEXTO = 15;      // Branco brilhante

// Posições e pontuação
int bolaX, bolaY;
int dirX, dirY;
int raqueteJogadorY, raqueteComputadorY;
int pontosJogador = 0, pontosComputador = 0;
bool jogoAtivo = true;

// Configurações e Dificuldade
const int TAM_RAQUETE = 4;
int contadorIA = 0;
int atrasoIA = 2;       // Define a dificuldade (maior = mais fácil)
int velocidadeJogo = 50;

void mudarCor(int cor) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), cor);
}

void esconderCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void resetarCursor() {
    COORD coord = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void mostrarMenu() {
    system("cls");
    mudarCor(COR_PAREDE);
    cout << "========================================" << endl;
    mudarCor(COR_BOLA);
    cout << "             P O N G   C++              " << endl;
    mudarCor(COR_PAREDE);
    cout << "========================================" << endl << endl;

    mudarCor(COR_TEXTO);
    cout << "Escolhe a dificuldade do Computador:" << endl << endl;

    mudarCor(COR_JOGADOR);
    cout << "  [1] Facil   (Computador lento)" << endl;
    mudarCor(COR_BOLA);
    cout << "  [2] Medio   (Equilibrado)" << endl;
    mudarCor(COR_COMPUTADOR);
    cout << "  [3] Dificil (Reflexos rapidos)" << endl << endl;

    mudarCor(COR_REDE);
    cout << "  [4] Sair" << endl << endl;
    mudarCor(COR_TEXTO);
    cout << "Controlos em jogo: 'W' (Cima) | 'S' (Baixo) | 'X' (Menu)" << endl;

    char escolha = 0;
    while (escolha < '1' || escolha > '4') {
        if (_kbhit()) {
            escolha = _getch();
        }
    }

    if (escolha == '1') {
        atrasoIA = 3;
        velocidadeJogo = 55;
        jogoAtivo = true;
    } else if (escolha == '2') {
        atrasoIA = 2;
        velocidadeJogo = 50;
        jogoAtivo = true;
    } else if (escolha == '3') {
        atrasoIA = 1;
        velocidadeJogo = 40;
        jogoAtivo = true;
    } else if (escolha == '4') {
        exit(0);
    }
}

void iniciarBola() {
    bolaX = LARGURA / 2;
    bolaY = ALTURA / 2;
    dirX = (rand() % 2 == 0) ? 1 : -1;
    dirY = (rand() % 2 == 0) ? 1 : -1;
}

void iniciarJogo() {
    srand(time(0));
    pontosJogador = 0;
    pontosComputador = 0;
    raqueteJogadorY = ALTURA / 2 - TAM_RAQUETE / 2;
    raqueteComputadorY = ALTURA / 2 - TAM_RAQUETE / 2;
    iniciarBola();
}

void desenhar() {
    resetarCursor();

    // Parede superior
    mudarCor(COR_PAREDE);
    for (int i = 0; i < LARGURA + 2; i++) cout << "#";
    cout << endl;

    // Área de jogo
    for (int y = 0; y < ALTURA; y++) {
        for (int x = 0; x < LARGURA; x++) {
            if (x == 0) {
                mudarCor(COR_PAREDE);
                cout << "#";
            }

            if (x == bolaX && y == bolaY) {
                mudarCor(COR_BOLA);
                cout << "O";
            } else if (x == 1 && y >= raqueteJogadorY && y < raqueteJogadorY + TAM_RAQUETE) {
                mudarCor(COR_JOGADOR);
                cout << "|";
            } else if (x == LARGURA - 2 && y >= raqueteComputadorY && y < raqueteComputadorY + TAM_RAQUETE) {
                mudarCor(COR_COMPUTADOR);
                cout << "|";
            } else if (x == LARGURA / 2) {
                mudarCor(COR_REDE);
                cout << ".";
            } else {
                cout << " ";
            }

            if (x == LARGURA - 1) {
                mudarCor(COR_PAREDE);
                cout << "#";
            }
        }
        cout << endl;
    }

    // Parede inferior
    mudarCor(COR_PAREDE);
    for (int i = 0; i < LARGURA + 2; i++) cout << "#";
    cout << endl;

    // Placar colorido
    mudarCor(COR_JOGADOR);
    cout << "Tu (W/S): " << pontosJogador;
    mudarCor(COR_TEXTO);
    cout << "  |  ";
    mudarCor(COR_COMPUTADOR);
    cout << "Computador: " << pontosComputador << "   " << endl;

    mudarCor(COR_TEXTO);
    cout << "Prime 'X' para voltar ao menu." << endl;
}

void lerInput() {
    if (_kbhit()) {
        char tecla = _getch();
        if ((tecla == 'w' || tecla == 'W') && raqueteJogadorY > 0) raqueteJogadorY--;
        if ((tecla == 's' || tecla == 'S') && raqueteJogadorY < ALTURA - TAM_RAQUETE) raqueteJogadorY++;
        if (tecla == 'x' || tecla == 'X') jogoAtivo = false;
    }
}

void atualizarIA() {
    contadorIA++;
    if (contadorIA % atrasoIA == 0) {
        int centroRaquete = raqueteComputadorY + (TAM_RAQUETE / 2);

        if (dirX > 0) {
            if (centroRaquete < bolaY && raqueteComputadorY < ALTURA - TAM_RAQUETE) {
                raqueteComputadorY++;
            } else if (centroRaquete > bolaY && raqueteComputadorY > 0) {
                raqueteComputadorY--;
            }
        }
    }
}

void atualizarLogica() {
    bolaX += dirX;
    bolaY += dirY;

    // Colisão com teto e chão
    if (bolaY <= 0 || bolaY >= ALTURA - 1) {
        dirY = -dirY;
    }

    // Colisão com a tua raquete (Esquerda)
    if (bolaX == 2 && bolaY >= raqueteJogadorY && bolaY < raqueteJogadorY + TAM_RAQUETE) {
        dirX = -dirX;
    }

    // Colisão com a raquete do Computador (Direita)
    if (bolaX == LARGURA - 3 && bolaY >= raqueteComputadorY && bolaY < raqueteComputadorY + TAM_RAQUETE) {
        dirX = -dirX;
    }

    // Pontuação
    if (bolaX <= 0) {
        pontosComputador++;
        iniciarBola();
    } else if (bolaX >= LARGURA - 1) {
        pontosJogador++;
        iniciarBola();
    }
}

int main() {
    esconderCursor();

    while (true) {
        mostrarMenu();
        system("cls");
        iniciarJogo();

        while (jogoAtivo) {
            desenhar();
            lerInput();
            atualizarIA();
            atualizarLogica();
            Sleep(velocidadeJogo);
        }
    }

    mudarCor(COR_TEXTO);
    return 0;
}
*/
