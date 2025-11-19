# Survivor Terminal

Um jogo de sobrevivência por turnos que roda diretamente no terminal/console. O objetivo é sobreviver o máximo de tempo possível coletando recursos e evitando inimigos.

## 🎮 Características

- **Mapa ASCII**: Jogo visualizado através de caracteres no terminal
- **Sistema de Turnos**: Jogador e inimigos se movem alternadamente
- **Sistema de Vida e Stamina**: Gerencie seus recursos para sobreviver
- **Inimigos Inteligentes**: Inimigos perseguem o jogador automaticamente
- **Recursos Coletáveis**: Colete recursos para recuperar vida, stamina ou ganhar pontos
- **Cross-platform**: Funciona em Windows, Linux e macOS

## 🎯 Objetivo

Sobreviva o máximo de turnos possível coletando recursos (`*`) e evitando inimigos (`#`). Quando sua vida chegar a zero, o jogo termina.

## 🕹️ Controles

- **W** - Mover para cima
- **A** - Mover para esquerda
- **S** - Mover para baixo
- **D** - Mover para direita
- **Q** - Sair do jogo

## 📋 Símbolos do Jogo

- `@` - Jogador
- `#` - Inimigo
- `*` - Recurso coletável
- `.` - Espaço vazio
- `#` (bordas) - Limites do mapa

## 🛠️ Compilação

### Linux/macOS

```bash
make
```

Ou manualmente:

```bash
g++ -std=c++11 -Wall -Wextra -o survivor_terminal main.cpp
```

### Windows

```bash
g++ -std=c++11 -Wall -Wextra -o survivor_terminal.exe main.cpp
```

## 🚀 Execução

### Linux/macOS

```bash
./survivor_terminal
```

Ou usando o Makefile:

```bash
make run
```

### Windows

```bash
survivor_terminal.exe
```

## 📊 Sistema de Jogo

### Atributos do Jogador

- **Vida**: Diminui quando atingido por inimigos (dano: -10 por colisão)
- **Stamina**: Diminui ao se mover (-2 por movimento) e naturalmente (-1 por turno)
- **Pontos**: Aumenta ao coletar recursos especiais (+50 pontos)

### Recursos

Existem 3 tipos de recursos que aparecem aleatoriamente no mapa:

1. **Recurso de Vida** (tipo 0): Restaura +20 de vida
2. **Recurso de Stamina** (tipo 1): Restaura +30 de stamina
3. **Recurso de Pontos** (tipo 2): Adiciona +50 pontos

### Inimigos

- 5 inimigos são gerados aleatoriamente no mapa no início do jogo
- Eles perseguem o jogador automaticamente a cada turno
- Se um inimigo alcançar o jogador, causa 10 de dano

## 🎲 Mecânicas

1. **Movimentação**: O jogador se move usando WASD, consumindo stamina
2. **Perseguição**: Inimigos se movem em direção ao jogador a cada turno
3. **Colisão**: Se um inimigo alcançar o jogador, causa dano
4. **Coleta**: Ao passar sobre um recurso, ele é coletado automaticamente
5. **Game Over**: O jogo termina quando a vida do jogador chega a zero

## 🔧 Configurações

Você pode modificar as constantes no início do arquivo `main.cpp`:

```cpp
const int MAPA_LARGURA = 30;    // Largura do mapa
const int MAPA_ALTURA = 15;     // Altura do mapa
const int NUM_INIMIGOS = 5;     // Número de inimigos
const int NUM_RECURSOS = 10;    // Número de recursos
```

## 📝 Estrutura do Código

- **Jogador**: Struct com posição, vida, stamina e pontos
- **Inimigo**: Struct com posição e estado ativo
- **Recurso**: Struct com posição, tipo e estado de coleta
- **SurvivorTerminal**: Classe principal que gerencia todo o jogo

## 🎨 Melhorias Futuras

Possíveis expansões do jogo:

- Sistema de armas e ataques
- Diferentes tipos de inimigos com comportamentos variados
- Sistema de inventário
- Geração procedural de mapas
- Sistema de salvamento/carregamento
- Níveis de dificuldade
- Power-ups especiais
- Sistema de ondas/rounds

## 📄 Licença

Este projeto é livre para uso e modificação.

## 👨‍💻 Desenvolvido com

- C++11
- Terminal/Console ASCII
- Cross-platform compatibility

---

**Divirta-se sobrevivendo!** 🎮

