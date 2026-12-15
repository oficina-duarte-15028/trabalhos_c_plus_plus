#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ==========================================
// PALETA DE CORES ANSI (ESTILO FORTNITE)
// ==========================================
namespace Cor {
    const string RESET      = "\033[0m";
    const string NEGRITO    = "\033[1m";
    const string DIM        = "\033[2m";
    const string ITALICO    = "\033[3m";

    // Cores Principais & Raridades
    const string INFINITA   = "\033[38;5;51m";   // Ciano Neon / Infinita
    const string MITICA     = "\033[38;5;220m";  // Dourado Brilhante
    const string LENDARIA   = "\033[38;5;208m";  // Laranja Fortnite
    const string EPICA      = "\033[38;5;135m";  // Roxo Vibrante
    const string RARA       = "\033[38;5;39m";   // Azul V-Bucks
    const string INCOMUM    = "\033[38;5;46m";   // Verde Lima

    // UI & Destaques
    const string TITULO     = "\033[38;5;226m";  // Amarelo Fortnite
    const string BORDA      = "\033[38;5;99m";   // Roxo Escuro / Indigo
    const string TEXTO      = "\033[38;5;255m";  // Branco Puro
    const string ALERTA     = "\033[38;5;196m";  // Vermelho
    const string FUNDO_AZUL = "\033[48;5;19m";   // Fundo Azul Escuro
}

// ==========================================
// ESTRUTURAS DE DADOS DA TEMPORADA
// ==========================================
struct Arma {
    string nome;
    string tipo;
    string raridade;
    string corRaridade;
    string danoCorpoCabeca;
    string mecanicaEspecial;
};

struct LocalMapa {
    string nome;
    string regiao;
    string destaque;
};

struct SkinPasse {
    string nome;
    int nivelDesbloqueio;
    string estiloExtra;
    string raridade;
};

struct Mecanica {
    string titulo;
    string resumo;
};

// ==========================================
// CLASSE PRINCIPAL DA ENCICLOPÉDIA
// ==========================================
class EnciclopediaFortnite {
private:
    vector<Arma> armas;
    vector<LocalMapa> locais;
    vector<SkinPasse> skins;
    vector<Mecanica> mecanicas;

    void inicializarDados() {
        // --- ARSENAL (ATUALIZAÇÃO v44.00) ---
        armas = {
            {"Stampede SMG", "Submetralhadora", "Infinita / Variada", Cor::INFINITA, "Rápido / Overdrive", "Permite correr (sprint) e disparar ao mesmo tempo, recarrega ao correr e aplica efeito Slap."},
            {"Shatterpoint Shotgun", "Espingarda", "Infinita / Lendária", Cor::LENDARIA, "97 Corpo / 155 Cabeça", "Dispara um projétil de ação por alavanca que ricocheteia e explode em fragmentos."},
            {"Knock Tally Shotgun", "Espingarda Auto", "Infinita / Lendária", Cor::LENDARIA, "39 Corpo / 58 Cabeça", "Totalmente automática; o carregador aumenta de tamanho a cada inimigo derrubado."},
            {"Last Gasp Pistol", "Revólver (5 tiros)", "Infinita / Épica", Cor::EPICA, "Alto Impacto Final", "Revólver de 5 munições onde a última bala causa dano massivo extra."},
            {"Shield Breaker AR", "Rifle de Assalto", "Rara / Lendária", Cor::RARA, "Cadência Alta", "Focado em destruir escudos inimigos com bónus de dano contra proteção."},
            {"Crown Holder AR", "Rifle de Assalto", "Épica / Lendária", Cor::EPICA, "Médio Alcance", "Rifle pesado equipado com mira de médio alcance e alta precisão."},
            {"Wall Warden DMR", "Rifle de Atirador", "Rara / Lendária", Cor::RARA, "Longo Alcance", "Arma de precisão projetada para combates próximos à Grande Muralha."},
            {"Thunder Shotgun", "Espingarda Pump", "Retorno (Cap. 4)", Cor::LENDARIA, "113 Corpo / 180 Cabeça", "Clássica espingarda de dois tiros simultâneos de volta do cofre."},
            {"Thor's Stormbreaker", "Item Mítico", "Mítica (Marvel)", Cor::MITICA, "Área / Voo", "Permite voar, arremessar o machado e cair esmagando o terreno."},
            {"Gambit's Deck", "Arma Especial", "Mítica (X-Men)", Cor::MITICA, "Explosivo", "Lança cartas carregadas com energia cinética que explodem ao impacto."},
            {"Cyclops' Visor", "Item Mítico", "Mítica (X-Men)", Cor::MITICA, "Feixe Óptico", "Dispara uma rajada de energia contínua de alto impacto."},
            {"Mjolnir", "Relíquia Global", "Infinita Única", Cor::INFINITA, "Desbloqueio Global", "Sela uma cratera no mapa; desbloqueado apenas após algum jogador vencer 22 partidas seguidas."}
        };

        // --- MAPA: BARRIER BAY (14 POIs) ---
        locais = {
            {"Signal Summit", "Norte", "Ponto alto de comunicações com vista panorâmica do continente."},
            {"Ripe Retreat", "Norte", "Área arborizada e tranquila com loot inicial consistente."},
            {"Weeping Waters", "Norte", "Zona úmida próxima ao grande lago central."},
            {"Slurp Station", "Norte", "Instalação industrial saturada de Slurp para escudo rápido."},
            {"Biters Bay", "Costa Oeste", "Baía costeira movimentada com rotas de fuga aquáticas."},
            {"Ruins Reef", "Costa Oeste", "Recifes antigos com ruínas submersas e baús escondidos."},
            {"Flaming Fields", "Costa Oeste", "Campos agrícolas marcados por batalhas intensas."},
            {"Peely's Point", "Centro", "Ponto turístico temático do Embananado no coração da ilha."},
            {"Rifted Relics", "Centro", "Zona de anomalias dimensionais próxima à cratera do Mjolnir."},
            {"Hungry Heights", "Centro", "Elevação estratégica central com torres de vigilância."},
            {"Wallside Watch", "Leste (Muralha)", "Posto avançado encostado na misteriosa Grande Muralha."},
            {"Burdies", "Leste (Muralha)", "Assentamento fortificado na fronteira leste do mapa."},
            {"Pitcher's Pit", "Sul", "Arena rebaixada ideal para combates frenéticos de curta distância."},
            {"Bluebell Bluffs", "Sul", "Penhascos floridos no extremo sul de Barrier Bay."}
        };

        // --- PASSE DE BATALHA: INFINITE SEASON 1 ---
        skins = {
            {"Rosie (Sprite Medic)", 1, "Casual Rosie + estilos de mestria de Sprites", "Altamente Customizável"},
            {"Aria", 10, "Pastel Dream Aria (Nível 20)", "Original Fortnite"},
            {"Asher", 10, "Risky Asher (Nível 20)", "Original Fortnite"},
            {"Brite Warden", 35, "Technet Brite Warden (Nível 45)", "Guardiã da Muralha"},
            {"Warden Peely", 35, "Winter Warden Peely (Nível 45)", "Lendária / Icônica"},
            {"Shakira", 60, "She Wolf Shakira (Nível 70)", "Série Ícones"},
            {"Vexx", 60, "Niterave Vexx (Nível 70)", "Original Fortnite"},
            {"Doomsday Thor", 85, "Thor, Deus do Trovão (Visual Realista)", "Série Marvel"}
        };

        // --- NOVAS MECÂNICAS E SISTEMAS ---
        mecanicas = {
            {"Sistema 'Infinite' & Runs", "Vencer uma partida transforma você em um 'Infinite'. Na partida seguinte, você invade a ilha já com o seu loadout vencedor."},
            {"Raridade Infinita & Cofres", "Armas de raridade Infinita possuem efeitos únicos e ficam em 6 Infinity Vaults e Torres que só abrem quando um Infinite entra na partida."},
            {"Wall Walkers (Mobilidade)", "Novo item que permite escalar paredes e penhascos verticalmente sem precisar abaixar a sua arma."},
            {"Battle Royale Primeira Pessoa", "Novo modo por tempo limitado (LTM) para 100 jogadores em Zero Build jogado inteiramente em primeira pessoa."},
            {"SpriteDeck (10 Novos Sprites)", "Pequenas criaturas espalhadas por Barrier Bay (21 variantes no total) que concedem bônus passivos, como carregar 2 armas Infinitas."}
        };
    }

    void configurarConsole() {
        #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
        #endif
    }

    void limparTela() {
        cout << "\033[2J\033[1;1H";
    }

    void pausar() {
        cout << "\n" << Cor::DIM << "Pressione ENTER para voltar ao menu principal..." << Cor::RESET;
        cin.ignore();
        cin.get();
    }

    string paraMinusculo(string texto) {
        transform(texto.begin(), texto.end(), texto.begin(), ::tolower);
        return texto;
    }

    void exibirCabecalho() {
        cout << Cor::BORDA << "╔══════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "║" << Cor::FUNDO_AZUL << Cor::TITULO << Cor::NEGRITO
             << "            ∞  FORTNITE: INFINITE - TEMPORADA 1 (v44.00)  ∞                   "
             << Cor::RESET << Cor::BORDA << "║\n";
        cout << "║" << Cor::INFINITA
             << "        Enciclopédia Oficial • Mapa: Barrier Bay • Era Sem Capítulos          "
             << Cor::BORDA << "║\n";
        cout << "╚══════════════════════════════════════════════════════════════════════════════╝" << Cor::RESET << "\n\n";
    }

public:
    EnciclopediaFortnite() {
        configurarConsole();
        inicializarDados();
    }

    void mostrarArsenal() {
        limparTela();
        exibirCabecalho();
        cout << Cor::LENDARIA << Cor::NEGRITO << " [ ARSENAL & ARMAS MÍTICAS / INFINITAS ]\n" << Cor::RESET;
        cout << Cor::DIM << " Nota: Todas as 19 armas da temporada anterior foram para o cofre.\n\n" << Cor::RESET;

        for (const auto& a : armas) {
            cout << Cor::BORDA << " ┌────────────────────────────────────────────────────────────────────────────┐\n";
            cout << " │ " << a.corRaridade << Cor::NEGRITO << left << setw(24) << a.nome << Cor::RESET
                 << Cor::DIM << " | Tipo: " << Cor::TEXTO << setw(18) << a.tipo
                 << Cor::DIM << " | Dano: " << Cor::TITULO << setw(18) << a.danoCorpoCabeca << Cor::BORDA << "│\n";
            cout << " │ " << Cor::DIM << "Raridade: " << a.corRaridade << left << setw(65) << a.raridade << Cor::BORDA << "│\n";

cout << " │ " << Cor::TEXTO << left << setw(75) << a.mecanicaEspecial << Cor::BORDA << "│\n";
cout << " └────────────────────────────────────────────────────────────────────────────┘\n" << Cor::RESET;
}
pausar();
}
void mostrarMapa() {
limparTela();
exibirCabecalho();
cout << Cor::INCOMUM << Cor::NEGRITO << " [ MAPA: BARRIER BAY - 14 PONTOS DE INTERESSE NOMEADOS ]\n" << Cor::RESET;
cout << Cor::DIM << " Continente costeiro dividido a leste por uma Grande Muralha misteriosa.\n\n" << Cor::RESET;
cout << Cor::BORDA << " ┌──────────────────────┬────────────────────┬──────────────────────────────────┐\n";
cout << " │ " << Cor::TITULO << left << setw(20) << "LOCAL (POI)" << Cor::BORDA << " │ "
<< Cor::INFINITA << setw(18) << "REGIÃO" << Cor::BORDA << " │ "
<< Cor::TEXTO << setw(32) << "DESTAQUE TÁTICO" << Cor::BORDA << " │\n";
cout << " ├──────────────────────┼────────────────────┼──────────────────────────────────┤\n";
for (const auto& l : locais) {
cout << " │ " << Cor::NEGRITO << Cor::TEXTO << left << setw(20) << l.nome << Cor::BORDA << " │ "
<< Cor::RARA << setw(18) << l.regiao << Cor::BORDA << " │ "
<< Cor::DIM << setw(32) << l.destaque.substr(0, 32) << Cor::BORDA << " │\n";
}
cout << " └──────────────────────┴────────────────────┴──────────────────────────────────┘\n" << Cor::RESET;
cout << "\n" << Cor::MITICA << " ★ Extra: " << Cor::TEXTO << "O mapa também conta com 8 Ruínas Infinitas, 6 Cofres Infinitos e a cratera do Mjolnir.\n" << Cor::RESET;
pausar();
}
void mostrarPasseBatalha() {
limparTela();
exibirCabecalho();
cout << Cor::EPICA << Cor::NEGRITO << " [ PASSE DE BATALHA: INFINITE SEASON 1 (8 TRAJES) ]\n" << Cor::RESET;
cout << Cor::DIM << " Ativo de 5 de Dezembro de 2026 até 3 de Março de 2027.\n\n" << Cor::RESET;
for (const auto& s : skins) {
cout << "  " << Cor::TITULO << "★ Nível " << setw(2) << s.nivelDesbloqueio << " » "
<< Cor::NEGRITO << Cor::TEXTO << left << setw(24) << s.nome
<< Cor::EPICA << "[" << s.raridade << "]\n"
<< Cor::DIM << "     └─ Estilo Bônus: " << Cor::INFINITA << s.estiloExtra << "\n\n" << Cor::RESET;
}
pausar();
}
void mostrarMecanicas() {
limparTela();
exibirCabecalho();
cout << Cor::INFINITA << Cor::NEGRITO << " [ NOVAS MECÂNICAS, SPRITES & MODOS DE JOGO ]\n\n" << Cor::RESET;
for (const auto& m : mecanicas) {
cout << Cor::TITULO << " ◆ " << Cor::NEGRITO << m.titulo << "\n" << Cor::RESET;
cout << "   " << Cor::TEXTO << m.resumo << "\n\n" << Cor::RESET;
}
pausar();
}
void pesquisarEnciclopedia() {
limparTela();
exibirCabecalho();
cout << Cor::TITULO << " 🔍 PESQUISA GLOBAL NA ENCICLOPÉDIA\n" << Cor::RESET;
cout << " Digite um termo (ex: Thor, Shotgun, Muralha, Shakira, Wall, Peely): ";
string termo;
cin.ignore();
getline(cin, termo);
string busca = paraMinusculo(termo);
bool encontrou = false;
cout << "\n" << Cor::INFINITA << " Resultados para '" << termo << "':\n" << Cor::RESET;
cout << Cor::BORDA << " ──────────────────────────────────────────────────────────────────────────────\n" << Cor::RESET;
for (const auto& a : armas) {
if (paraMinusculo(a.nome).find(busca) != string::npos || paraMinusculo(a.mecanicaEspecial).find(busca) != string::npos) {
cout << Cor::LENDARIA << " [ARMA] " << Cor::NEGRITO << a.nome << Cor::RESET << " - " << a.mecanicaEspecial << "\n";
encontrou = true;
}
}
for (const auto& l : locais) {
if (paraMinusculo(l.nome).find(busca) != string::npos || paraMinusculo(l.regiao).find(busca) != string::npos || paraMinusculo(l.destaque).find(busca) != string::npos) {
cout << Cor::INCOMUM << " [MAPA] " << Cor::NEGRITO << l.nome << Cor::RESET << " (" << l.regiao << ") - " << l.destaque << "\n";
encontrou = true;
}
}
for (const auto& s : skins) {
if (paraMinusculo(s.nome).find(busca) != string::npos || paraMinusculo(s.estiloExtra).find(busca) != string::npos) {
cout << Cor::EPICA << " [SKIN] " << Cor::NEGRITO << s.nome << Cor::RESET << " (Nível " << s.nivelDesbloqueio << ") - " << s.estiloExtra << "\n";
encontrou = true;
}
}
for (const auto& m : mecanicas) {
if (paraMinusculo(m.titulo).find(busca) != string::npos || paraMinusculo(m.resumo).find(busca) != string::npos) {
cout << Cor::INFINITA << " [SISTEMA] " << Cor::NEGRITO << m.titulo << Cor::RESET << " - " << m.resumo << "\n";
encontrou = true;
}
}
if (!encontrou) {
cout << Cor::ALERTA << " Nenhum registro encontrado na base de dados da v44.00.\n" << Cor::RESET;
}
cout << "\n" << Cor::DIM << "Pressione ENTER para continuar..." << Cor::RESET;
cin.get();
}
void executar() {
int opcao = -1;
while (opcao != 0) {
limparTela();
exibirCabecalho();
cout << Cor::TEXTO << " Selecione uma categoria para explorar:\n\n";
cout << "  " << Cor::LENDARIA << "[1]" << Cor::TEXTO << " Arsenal, Armas Infinitas & Poderes Míticos\n";
cout << "  " << Cor::INCOMUM  << "[2]" << Cor::TEXTO << " Mapa: Barrier Bay (Todos os 14 Locais)\n";
cout << "  " << Cor::EPICA    << "[3]" << Cor::TEXTO << " Passe de Batalha (Skins, Níveis & Estilos)\n";
cout << "  " << Cor::INFINITA << "[4]" << Cor::TEXTO << " Mecânicas: Sistema Infinite, Sprites & Primeira Pessoa\n";
cout << "  " << Cor::TITULO   << "[5]" << Cor::TEXTO << " Pesquisar na Enciclopédia\n";
cout << "  " << Cor::ALERTA   << "[0]" << Cor::TEXTO << " Sair\n\n";
cout << Cor::BORDA << " ➤ Escolha uma opção: " << Cor::TITULO;
if (!(cin >> opcao)) {
cin.clear();
cin.ignore(10000, '\n');
opcao = -1;
}
switch (opcao) {
case 1: mostrarArsenal(); break;
case 2: mostrarMapa(); break;
case 3: mostrarPasseBatalha(); break;
case 4: mostrarMecanicas(); break;
case 5: pesquisarEnciclopedia(); break;
case 0: cout << Cor::INFINITA << "\n Até a próxima Vitória Royale em Barrier Bay!\n" << Cor::RESET; break;
default: break;
}
}
}
};
int main() {
EnciclopediaFortnite app;
app.executar();
return 0;
}
