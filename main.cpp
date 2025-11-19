#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
#endif

using namespace std;

// Constantes do jogo
const int MAPA_LARGURA = 30;
const int MAPA_ALTURA = 15;
const int NUM_INIMIGOS = 5;
const int NUM_RECURSOS = 10;

// Símbolos do jogo
const char VAZIO = '.';
const char JOGADOR = '@';
const char INIMIGO = '#';
const char RECURSO = '*';

// Estrutura do Jogador
struct Jogador {
    int x, y;
    int vida;
    int vidaMaxima;
    int stamina;
    int staminaMaxima;
    int pontos;
    
    Jogador() : x(1), y(1), vida(100), vidaMaxima(100), 
                stamina(100), staminaMaxima(100), pontos(0) {}
};

// Estrutura do Inimigo
struct Inimigo {
    int x, y;
    bool ativo;
    
    Inimigo() : x(0), y(0), ativo(false) {}
};

// Estrutura do Recurso
struct Recurso {
    int x, y;
    bool coletado;
    int tipo; // 0 = vida, 1 = stamina, 2 = pontos
    
    Recurso() : x(0), y(0), coletado(false), tipo(0) {}
};

// Classe do Jogo
class SurvivorTerminal {
private:
    char mapa[MAPA_ALTURA][MAPA_LARGURA];
    Jogador jogador;
    vector<Inimigo> inimigos;
    vector<Recurso> recursos;
    int turno;
    
    // Limpa o terminal
    void limparTela() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }
    
    // Inicializa o mapa
    void inicializarMapa() {
        for (int i = 0; i < MAPA_ALTURA; i++) {
            for (int j = 0; j < MAPA_LARGURA; j++) {
                mapa[i][j] = VAZIO;
            }
        }
    }
    
    // Coloca elementos no mapa
    void atualizarMapa() {
        inicializarMapa();
        
        // Coloca recursos
        for (const auto& recurso : recursos) {
            if (!recurso.coletado) {
                mapa[recurso.y][recurso.x] = RECURSO;
            }
        }
        
        // Coloca inimigos
        for (const auto& inimigo : inimigos) {
            if (inimigo.ativo) {
                mapa[inimigo.y][inimigo.x] = INIMIGO;
            }
        }
        
        // Coloca jogador
        mapa[jogador.y][jogador.x] = JOGADOR;
    }
    
    // Desenha o mapa na tela
    void desenharMapa() {
        limparTela();
        
        // Desenha borda superior
        for (int j = 0; j < MAPA_LARGURA + 2; j++) {
            cout << "#";
        }
        cout << endl;
        
        // Desenha mapa
        for (int i = 0; i < MAPA_ALTURA; i++) {
            cout << "#";
            for (int j = 0; j < MAPA_LARGURA; j++) {
                cout << mapa[i][j];
            }
            cout << "#" << endl;
        }
        
        // Desenha borda inferior
        for (int j = 0; j < MAPA_LARGURA + 2; j++) {
            cout << "#";
        }
        cout << endl;
    }
    
    // Desenha informações do jogador
    void desenharInfo() {
        cout << "\n=== SURVIVOR TERMINAL ===" << endl;
        cout << "Turno: " << turno << endl;
        cout << "Vida: [" << jogador.vida << "/" << jogador.vidaMaxima << "] ";
        for (int i = 0; i < 20; i++) {
            if (i < (jogador.vida * 20 / jogador.vidaMaxima)) {
                cout << "█";
            } else {
                cout << "░";
            }
        }
        cout << endl;
        
        cout << "Stamina: [" << jogador.stamina << "/" << jogador.staminaMaxima << "] ";
        for (int i = 0; i < 20; i++) {
            if (i < (jogador.stamina * 20 / jogador.staminaMaxima)) {
                cout << "█";
            } else {
                cout << "░";
            }
        }
        cout << endl;
        
        cout << "Pontos: " << jogador.pontos << endl;
        cout << "\nControles: W (cima), A (esquerda), S (baixo), D (direita), Q (sair)" << endl;
    }
    
    // Verifica se a posição é válida
    bool posicaoValida(int x, int y) {
        return x >= 0 && x < MAPA_LARGURA && y >= 0 && y < MAPA_ALTURA;
    }
    
    // Verifica se a posição está livre
    bool posicaoLivre(int x, int y) {
        if (!posicaoValida(x, y)) return false;
        
        // Verifica se não há inimigo
        for (const auto& inimigo : inimigos) {
            if (inimigo.ativo && inimigo.x == x && inimigo.y == y) {
                return false;
            }
        }
        
        return true;
    }
    
    // Move o jogador
    void moverJogador(char direcao) {
        int novoX = jogador.x;
        int novoY = jogador.y;
        
        switch (direcao) {
            case 'w':
            case 'W':
                novoY--;
                break;
            case 's':
            case 'S':
                novoY++;
                break;
            case 'a':
            case 'A':
                novoX--;
                break;
            case 'd':
            case 'D':
                novoX++;
                break;
        }
        
        if (posicaoValida(novoX, novoY)) {
            jogador.x = novoX;
            jogador.y = novoY;
            
            // Consome stamina ao se mover
            if (jogador.stamina > 0) {
                jogador.stamina -= 2;
            }
        }
    }
    
    // Move os inimigos em direção ao jogador
    void moverInimigos() {
        for (auto& inimigo : inimigos) {
            if (!inimigo.ativo) continue;
            
            int dx = 0, dy = 0;
            
            // Calcula direção em relação ao jogador
            if (inimigo.x < jogador.x) dx = 1;
            else if (inimigo.x > jogador.x) dx = -1;
            
            if (inimigo.y < jogador.y) dy = 1;
            else if (inimigo.y > jogador.y) dy = -1;
            
            // Move na direção do jogador (prioriza uma direção por vez)
            int novoX = inimigo.x;
            int novoY = inimigo.y;
            
            if (abs(dx) > abs(dy)) {
                novoX += dx;
            } else if (dy != 0) {
                novoY += dy;
            } else if (dx != 0) {
                novoX += dx;
            }
            
            // Verifica se pode mover
            if (posicaoValida(novoX, novoY)) {
                // Não move se o jogador estiver lá
                if (novoX != jogador.x || novoY != jogador.y) {
                    inimigo.x = novoX;
                    inimigo.y = novoY;
                }
            }
        }
    }
    
    // Verifica colisões
    void verificarColisoes() {
        // Verifica colisão com inimigos
        for (auto& inimigo : inimigos) {
            if (inimigo.ativo && inimigo.x == jogador.x && inimigo.y == jogador.y) {
                jogador.vida -= 10;
                cout << "\n[!] Você foi atingido por um inimigo! -10 de vida" << endl;
                if (jogador.vida < 0) jogador.vida = 0;
            }
        }
        
        // Verifica coleta de recursos
        for (auto& recurso : recursos) {
            if (!recurso.coletado && recurso.x == jogador.x && recurso.y == jogador.y) {
                recurso.coletado = true;
                
                switch (recurso.tipo) {
                    case 0: // Vida
                        jogador.vida = min(jogador.vidaMaxima, jogador.vida + 20);
                        cout << "\n[+] Recurso coletado! +20 de vida" << endl;
                        break;
                    case 1: // Stamina
                        jogador.stamina = min(jogador.staminaMaxima, jogador.stamina + 30);
                        cout << "\n[+] Recurso coletado! +30 de stamina" << endl;
                        break;
                    case 2: // Pontos
                        jogador.pontos += 50;
                        cout << "\n[+] Recurso coletado! +50 pontos" << endl;
                        break;
                }
            }
        }
    }
    
    // Reduz stamina naturalmente
    void reduzirStamina() {
        if (jogador.stamina > 0) {
            jogador.stamina--;
        }
    }
    
    // Inicializa inimigos
    void inicializarInimigos() {
        inimigos.clear();
        srand(time(nullptr));
        
        for (int i = 0; i < NUM_INIMIGOS; i++) {
            Inimigo inimigo;
            do {
                inimigo.x = rand() % MAPA_LARGURA;
                inimigo.y = rand() % MAPA_ALTURA;
            } while ((inimigo.x == jogador.x && inimigo.y == jogador.y) || 
                     !posicaoLivre(inimigo.x, inimigo.y));
            
            inimigo.ativo = true;
            inimigos.push_back(inimigo);
        }
    }
    
    // Inicializa recursos
    void inicializarRecursos() {
        recursos.clear();
        srand(time(nullptr));
        
        for (int i = 0; i < NUM_RECURSOS; i++) {
            Recurso recurso;
            do {
                recurso.x = rand() % MAPA_LARGURA;
                recurso.y = rand() % MAPA_ALTURA;
            } while ((recurso.x == jogador.x && recurso.y == jogador.y) ||
                     !posicaoLivre(recurso.x, recurso.y));
            
            recurso.tipo = rand() % 3;
            recurso.coletado = false;
            recursos.push_back(recurso);
        }
    }
    
    // Lê entrada do teclado
    char lerEntrada() {
        #ifdef _WIN32
            if (_kbhit()) {
                return _getch();
            }
            return 0;
        #else
            struct termios oldt, newt;
            char ch;
            int oldf;
            
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
            oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
            fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
            
            ch = getchar();
            
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            fcntl(STDIN_FILENO, F_SETFL, oldf);
            
            return ch;
        #endif
    }
    
    // Aguarda entrada do teclado (bloqueante)
    char aguardarEntrada() {
        #ifdef _WIN32
            return _getch();
        #else
            struct termios oldt, newt;
            char ch;
            
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
            
            ch = getchar();
            
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            
            return ch;
        #endif
    }

public:
    SurvivorTerminal() : turno(0) {
        jogador = Jogador();
        inicializarMapa();
        inicializarInimigos();
        inicializarRecursos();
    }
    
    // Loop principal do jogo
    void executar() {
        char entrada;
        
        while (jogador.vida > 0) {
            turno++;
            
            atualizarMapa();
            desenharMapa();
            desenharInfo();
            
            cout << "\nAguardando comando (W/A/S/D para mover, Q para sair)... ";
            entrada = aguardarEntrada();
            
            if (entrada == 'q' || entrada == 'Q') {
                cout << "\n\nJogo encerrado pelo jogador!" << endl;
                break;
            }
            
            moverJogador(entrada);
            reduzirStamina();
            moverInimigos();
            verificarColisoes();
        }
        
        // Tela de game over
        limparTela();
        cout << "\n\n";
        cout << "╔════════════════════════════════╗" << endl;
        cout << "║      GAME OVER!               ║" << endl;
        cout << "║                                ║" << endl;
        cout << "║  Turnos sobrevividos: " << turno << "        ║" << endl;
        cout << "║  Pontos finais: " << jogador.pontos << "            ║" << endl;
        cout << "╚════════════════════════════════╝" << endl;
        cout << "\nPressione qualquer tecla para sair...";
        aguardarEntrada();
    }
};

int main() {
    SurvivorTerminal jogo;
    jogo.executar();
    return 0;
}

