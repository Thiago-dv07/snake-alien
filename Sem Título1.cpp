/*
 * -------------------------------------------------------------------
 * SNAKE ALIEN 
 * -------------------------------------------------------------------
 * Desenvolvedor: Thiago Pereira de Paula (RA: 25349592-2)
 * Formação: 3º Período de Análise e Desenv. de Software
 * Matéria: Estrutura de Dados

 * * COMPILAÇÃO:
 * > g++ snake_alien.cpp -o snake_alien.exe
 * > Requer: Windows Terminal ou PowerShell (UTF-8 habilitado)

 * * ARQUITETURA DE SOFTWARE: 
 * - main()    -> Orquestrador do menu principal e fluxo de navegação.
 * - jogar()   -> Game Loop principal (Input, Update, Render).
 * - gotoxy()  -> Manipulação direta de coordenadas do console (Win32 API).
 * - HUD       -> Painel lateral dinâmico processado em tempo real.

 * * ESTRUTURAS DE DADOS UTILIZADAS:
 * - std::vector<Ponto> (Corpo)   -> Gerenciamento dinâmico da anatomia da cobra.
 * - std::vector<Ponto> (Frutas)  -> Vetor de objetos para múltiplos alvos simultâneos.
 * - std::vector<Registro>        -> Persistência e ordenação do Hall da Fama.
 * - File Stream (recordes.txt)   -> Persistência de dados em memória secundária.

 * * REQUISITOS FUNCIONAIS (RF):
 * - RF01: Controle via setas direcionais (Mapeamento de 224/BIOS).
 * - RF02: Sistema de níveis (Recruta -> Tenente -> Comandante) via pontuação.
 * - RF03: Evento "Estrelas" (Power-up temporário de 30s a cada 150 pts).
 * - RF04: Detecção de colisão (Bordas e Autocolisão).
 * - RF05: Hall da fama com persistência de arquivos e ordenação (Sort).

 * * REQUISITOS NÃO FUNCIONAIS (RNF):
 * - RNF01: Interface com suporte a Emojis UTF-8 (Code Page 65001).
 * - RNF02: Renderização otimizada via Windows.h (Sem flickering total).
 * - RNF03: Estilização por atributos de cor (SetConsoleTextAttribute).
 * -------------------------------------------------------------------
 */

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <fstream>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// --- CONFIGURAÇÕES ---
const int largura = 30; 
const int altura = 20;
const int totalFrutas = 15;
const int totalEstrelas = 10;
const int PONTOS_PARA_ESTRELAS = 150;
const int TEMPO_ESTRELAS = 30; 

struct Ponto { int x, y; };
struct Registro { string nome; int score; };

// --- FUNÇÕES ---

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x; coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void mudarCor(int cor) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), cor);
}

void ocultarCursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);
}

bool compararRegistros(const Registro& a, const Registro& b) {
    return a.score > b.score;
}

// --- TELAS INTERATIVAS ---

void desenharMenu(int selecionado) {
    gotoxy(0, 0);
    mudarCor(11);
    cout << "=============================================" << endl;
    mudarCor(13);
    cout << "|      \xF0\x9F\x90\x8D  S N A K E   A L I E N  \xF0\x9F\x91\xBE        |" << endl;
    mudarCor(11);
    cout << "=============================================" << endl;

    string opcoes[] = { 
        "INICIAR INVASAO \xF0\x9F\x91\xBE", 
        "MANUAL DO JOGO \xF0\x9F\x93\x96", 
        "HALL DA FAMA \xF0\x9F\x8F\x86", 
        "CREDITOS \xF0\x9F\x91\xA8\xE2\x80\x8D\xF0\x9F\x92\xBB", 
        "ABORTAR MISSAO \xE2\x9D\x8C" 
    };
    int cores[] = { 10, 11, 14, 13, 12 };

    for(int i = 0; i < 5; i++) {
        gotoxy(10, 5 + (i * 2));
        if (selecionado == i) { mudarCor(240); cout << " > " << opcoes[i] << " "; }
        else { mudarCor(cores[i]); cout << "   " << opcoes[i] << " "; }
    }

    mudarCor(7);
    gotoxy(0, 16);
    cout << "--------------------------------------------" << endl;
    cout << " Use as SETAS para navegar e ENTER para confirmar" << endl;
}

void exibirCreditos() {
    system("cls");
    mudarCor(11);
    cout << "\n\n  ==================================================" << endl;
    mudarCor(13);
    cout << "  |             DADOS DO DESENVOLVEDOR             |" << endl;
    mudarCor(11);
    cout << "  ==================================================" << endl;

    mudarCor(15);
    cout << "\n   NOME:" << endl;
    mudarCor(10);
    cout << "   > Thiago Pereira de Paula" << endl;

    mudarCor(15);
    cout << "\n   FORMACAO:" << endl;
    mudarCor(11);
    cout << "   > 3 Periodo de Analise e Desenv. de Software" << endl;

    mudarCor(15);
    cout << "\n   REGISTRO ACADEMICO (RA):" << endl;
    mudarCor(14);
    cout << "   > 25349592-2" << endl;

    mudarCor(15);
    cout << "\n   MATERIA:" << endl;
    mudarCor(13);
    cout << "   > Estrutura de Dados" << endl;

    mudarCor(11);
    cout << "\n  ==================================================" << endl;
    mudarCor(8);
    cout << "   Pressione qualquer tecla para retornar..." << endl;
    _getch();
}

void exibirHallDaFama() {
    system("cls");
    vector<Registro> recordes;
    ifstream ler("recordes.txt");
    string n; int s;
    while(ler >> n >> s) recordes.push_back({n, s});
    ler.close();

    sort(recordes.begin(), recordes.end(), compararRegistros);

    mudarCor(14);
    cout << "\n\n          \xF0\x9F\x8F\x86 HALL DA FAMA \xF0\x9F\x8F\x86" << endl;
    mudarCor(11);
    cout << "          ========================================" << endl;
    
    if(recordes.empty()) {
        mudarCor(15);
        cout << "          Nenhum dado de voo registrado ainda." << endl;
    } else {
        for(size_t i = 0; i < recordes.size() && i < 10; i++) {
            if(i == 0) mudarCor(14); 
            else if(i == 1) mudarCor(7); 
            else if(i == 2) mudarCor(6); 
            else mudarCor(15);
            cout << "          " << left << setw(15) << recordes[i].nome << " | " << recordes[i].score << " pts" << endl;
        }
    }

    mudarCor(11);
    cout << "          ========================================" << endl;
    mudarCor(8);
    cout << "\n    [R] Resetar Dados   |   [Qualquer Tecla] Voltar" << endl;

    int tecla = _getch();
    if (tecla == 'r' || tecla == 'R') {
        mudarCor(12);
        cout << "\n    Apagar registros? (S/N): ";
        char confirma = _getch();
        if (confirma == 's' || confirma == 'S') {
            ofstream apagar("recordes.txt", ios::trunc);
            apagar.close();
            cout << "\n    Memoria formatada!";
            Sleep(800);
        }
    }
}

void telaGameOver(string nome, int score) {
    system("cls");
    mudarCor(12);
    cout << "\n\n      ======================================" << endl;
    cout << "      |           G A M E  O V E R         |" << endl;
    cout << "      ======================================" << endl;
    mudarCor(15);
    cout << "\n              PILOTO: " << nome << endl;
    mudarCor(10);
    cout << "              SCORE FINAL: " << score << " pts" << endl;
    mudarCor(8);
    cout << "\n\n      Pressione qualquer tecla para voltar..." << endl;
    _getch();
}

// --- LÓGICA DO JOGO ---

int jogar(string nomePiloto) {
    ocultarCursor();
    system("cls");
    bool jogoAcabou = false, movendo = false;
    Ponto cabeca = {largura / 2, altura / 2};
    
    vector<Ponto> frutas;
    for(int i = 0; i < totalFrutas; i++) frutas.push_back({rand() % largura, rand() % altura});
    
    vector<Ponto> estrelas, corpo;
    char direcao = ' '; 
    int pontos = 0; 
    bool estrelasAtivas = false;
    bool cicloEstrelaDisponivel = true;
    time_t tempoInicioEstrela = 0;
    int tempoRestante = 0;

    while (!jogoAcabou) {
        gotoxy(0, 0);
        
        string corpoEmoji = "\xF0\x9F\x9F\xA3"; // Roxo
        string nivelStr = "RECRUTA";
        int corTexto = 5;

        if (pontos >= 200) { 
            corpoEmoji = "\xF0\x9F\x94\xB4"; // Vermelho
            nivelStr = "COMANDANTE";
            corTexto = 12;
        } 
        else if (pontos >= 100) { 
            corpoEmoji = "\xF0\x9F\x94\xB5"; // Azul
            nivelStr = "TENENTE";
            corTexto = 9;
        }

        if (estrelasAtivas) {
            corpoEmoji = "\xF0\x9F\x9F\xA1"; // Amarelo
            corTexto = 14;
        }

        mudarCor(11);
        for (int i = 0; i < (largura * 2) + 2; i++) cout << "-"; 
        cout << endl;

        for (int y = 0; y < altura; y++) {
            mudarCor(11); cout << "|"; mudarCor(7); 
            for (int x = 0; x < largura; x++) {
                if (x == cabeca.x && y == cabeca.y) cout << "\xF0\x9F\x91\xBE"; 
                else {
                    bool impresso = false;
                    if (estrelasAtivas) {
                        for (size_t i = 0; i < estrelas.size(); i++) {
                            if (estrelas[i].x == x && estrelas[i].y == y) {
                                mudarCor(14); cout << "\xE2\xAD\x90"; mudarCor(7); 
                                impresso = true; break;
                            }
                        }
                    }
                    if (!impresso) {
                        for (size_t i = 0; i < frutas.size(); i++) {
                            if (frutas[i].x == x && frutas[i].y == y) { 
                                cout << "\xF0\x9F\x8D\x8E"; impresso = true; break; 
                            }
                        }
                    }
                    if (!impresso) {
                        for (size_t i = 0; i < corpo.size(); i++) {
                            if (corpo[i].x == x && corpo[i].y == y) { 
                                mudarCor(corTexto); cout << corpoEmoji; mudarCor(7); 
                                impresso = true; break; 
                            }
                        }
                    }
                    if (!impresso) cout << "  ";
                }
            }
            mudarCor(11); cout << "|"; 

            int offX = (largura * 2) + 5;
            if (y == 0) { gotoxy(offX, y + 1); mudarCor(11); cout << "_________________________"; }
            if (y == 1) { gotoxy(offX, y + 1); mudarCor(11); cout << "|"; mudarCor(14); cout << "   PAINEL DE CONTROLE  "; mudarCor(11); cout << "|"; }
            if (y == 2) { gotoxy(offX, y + 1); mudarCor(11); cout << "_________________________"; }
            if (y == 4) { gotoxy(offX, y + 1); mudarCor(11); cout << "|"; mudarCor(15); cout << " PILOTO: " << left << setw(14) << nomePiloto; mudarCor(11); cout << "|"; }
            if (y == 5) { gotoxy(offX, y + 1); mudarCor(11); cout << "|"; mudarCor(10); cout << " PONTOS: " << left << setw(14) << pontos; mudarCor(11); cout << "|"; }
            if (y == 6) { gotoxy(offX, y + 1); mudarCor(11); cout << "|"; mudarCor(corTexto); cout << " NIVEL : " << left << setw(14) << nivelStr; mudarCor(11); cout << "|"; }
            
            if (y == 8) { 
                gotoxy(offX, y + 1); mudarCor(11); cout << "|"; 
                if (estrelasAtivas) {
                    mudarCor(14); cout << " TEMPO: " << right << setw(2) << tempoRestante << "s" << left << setw(11) << " " << " ";
                } else {
                    mudarCor(8); cout << " STATUS: EM MISSAO     ";
                }
                mudarCor(11); cout << "|";
            }
            if (y == 9) { gotoxy(offX, y + 1); mudarCor(11); cout << "_________________________"; }
            cout << endl;
        }

        mudarCor(11);
        for (int i = 0; i < (largura * 2) + 2; i++) cout << "-";
        cout << endl;

        if (pontos > 0 && pontos % PONTOS_PARA_ESTRELAS == 0 && !estrelasAtivas && cicloEstrelaDisponivel) {
            estrelasAtivas = true;
            tempoInicioEstrela = time(0);
            estrelas.clear();
            for(int i = 0; i < totalEstrelas; i++) estrelas.push_back({rand() % largura, rand() % altura});
            cicloEstrelaDisponivel = false;
        }

        if (estrelasAtivas) {
            tempoRestante = TEMPO_ESTRELAS - (int)(time(0) - tempoInicioEstrela);
            if (tempoRestante <= 0) { estrelasAtivas = false; estrelas.clear(); }
        } else {
            if (pontos % PONTOS_PARA_ESTRELAS != 0) cicloEstrelaDisponivel = true;
        }

        if (_kbhit()) {
            int tecla = _getch();
            if (tecla == 0 || tecla == 224) {
                tecla = _getch();
                switch(tecla) { 
                    case 72: tecla = 'w'; break; case 80: tecla = 's'; break; 
                    case 75: tecla = 'a'; break; case 77: tecla = 'd'; break; 
                }
            }
            tecla = tolower(tecla);
            if ((tecla == 'w' && direcao != 's') || (tecla == 's' && direcao != 'w') || 
                (tecla == 'a' && direcao != 'd') || (tecla == 'd' && direcao != 'a')) {
                direcao = (char)tecla; movendo = true;
            }
        }

        if (movendo) {
            Ponto ant = cabeca;
            if (direcao == 'w') cabeca.y--; else if (direcao == 's') cabeca.y++; 
            else if (direcao == 'a') cabeca.x--; else if (direcao == 'd') cabeca.x++;

            bool comeu = false;
            if (estrelasAtivas) {
                for (size_t i = 0; i < estrelas.size(); i++) {
                    if (cabeca.x == estrelas[i].x && cabeca.y == estrelas[i].y) {
                        pontos += 30; estrelas[i] = {rand() % largura, rand() % altura}; 
                        corpo.push_back(ant); comeu = true; break;
                    }
                }
            }

            if(!comeu) {
                for (size_t i = 0; i < frutas.size(); i++) {
                    if (cabeca.x == frutas[i].x && cabeca.y == frutas[i].y) {
                        pontos += 10; frutas[i] = {rand() % largura, rand() % altura}; 
                        corpo.push_back(ant); comeu = true; break;
                    }
                }
            }

            if (!comeu && !corpo.empty()) {
                for (int i = (int)corpo.size() - 1; i > 0; i--) corpo[i] = corpo[i - 1];
                corpo[0] = ant;
            } else if (comeu && !corpo.empty()){
                for (int i = (int)corpo.size() - 1; i > 0; i--) corpo[i] = corpo[i - 1];
                corpo[0] = ant;
            }
            
            if (cabeca.x < 0 || cabeca.x >= largura || cabeca.y < 0 || cabeca.y >= altura) jogoAcabou = true;
            for (size_t i = 0; i < corpo.size(); i++) 
                if (corpo[i].x == cabeca.x && corpo[i].y == cabeca.y) jogoAcabou = true;
        }
        Sleep(80);
    }
    return pontos;
}

int main() {
    SetConsoleOutputCP(65001); 
    srand((unsigned int)time(0)); 
    ocultarCursor();
    int selecionado = 0;
    
    while (true) {
        system("cls");
        desenharMenu(selecionado);
        int tecla = _getch();
        if (tecla == 224) {
            tecla = _getch();
            if (tecla == 72) { selecionado--; if (selecionado < 0) selecionado = 4; }
            if (tecla == 80) { selecionado++; if (selecionado > 4) selecionado = 0; }
        }
        else if (tecla == 13) { 
            if (selecionado == 0) { 
                system("cls");
                mudarCor(11); cout << "\n IDENTIFIQUE-SE, PILOTO: ";
                mudarCor(15); string nome; cin >> nome;
                int score = jogar(nome);
                telaGameOver(nome, score);
                ofstream arq("recordes.txt", ios::app); 
                if(arq.is_open()) { arq << nome << " " << score << endl; arq.close(); }
            }
            else if (selecionado == 1) {
                system("cls");
                mudarCor(11);
                cout << "\n\n  ==================================================" << endl;
                mudarCor(13);
                cout << "  |               MANUAL DO JOGO                   |" << endl;
                mudarCor(11);
                cout << "  ==================================================" << endl;

                mudarCor(15);
                cout << "\n   PILOTAGEM:" << endl;
                mudarCor(10);
                cout << "   > Use as SETAS do teclado para mover a nave." << endl;

                mudarCor(15);
                cout << "\n   SISTEMA DE PROGRESSAO:" << endl;
                mudarCor(9);
                cout << "   > 100 pts: Nivel TENENTE     \xF0\x9F\x94\xB5 (Azul)" << endl;
                mudarCor(12);
                cout << "   > 200 pts: Nivel COMANDANTE  \xF0\x9F\x94\xB4 (Vermelho)" << endl;

                mudarCor(15);
                cout << "\n   EVENTOS ESPECIAIS:" << endl;
                mudarCor(14);
                cout << "   > A cada 150 pts: ESTRELAS \xE2\xAD\x90 aparecem!" << endl;
                cout << "   > Modo Especial: Nave Amarela \xF0\x9F\x9F\xA1 por 30s." << endl;

                mudarCor(15);
                cout << "\n   PERIGOS:" << endl;
                mudarCor(12);
                cout << "   > Nao colida com as bordas ou com o corpo." << endl;

                mudarCor(11);
                cout << "\n  ==================================================" << endl;
                mudarCor(8);
                cout << "   Pressione qualquer tecla para retornar..." << endl;
                _getch();
            }
            else if (selecionado == 2) exibirHallDaFama();
            else if (selecionado == 3) exibirCreditos();
            else if (selecionado == 4) break; 
        }
    }
    return 0;
}
