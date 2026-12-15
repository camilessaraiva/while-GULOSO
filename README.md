# 🍬 while(GULOSO)

> Jogo desenvolvido em **C++** com a biblioteca **[Raylib](https://www.raylib.com/)** para a disciplina de Linguagem de Programação 1 (LP1) por estudantes da Universidade do Estado da Bahia.

---

## 📖 História

Após vários meteoros atingirem a Terra e liberarem radiação, os docinhos do mundo começaram a se transformar em doces do mal por meio de doces mutantes. Para evitar que seja tarde demais, a **Rainha Inês** convoca **Gulosity**, nosso herói, por meio de uma carta, confiando a ele a missão de usar toda a sua gulodice para devorar e acabar com esses doces antes que tomem conta de tudo.

---

## 🎮 Controles

- **`W`, `A`, `S`, `D`** ou **Setas direcionais (`↑`, `↓`, `←`, `→`)**: movimentam o Gulosity pelo cenário.
- **`ESC`**: abre o menu de pausa (com opções para **Continuar**, **Reiniciar Fase**, **Voltar ao Menu** e **Sair do Jogo**) e volta ao menu nas telas de configurações, regras e ranking.
- **Mouse**: navegação pelos menus, ajuste de volume e avanço das cutscenes.

![Gameplay do while(GULOSO)](Assets/images/gameplay.gif)

---

## 📜 Regras do Jogo

- O jogo possui **3 fases**, cada uma com limite de **5 minutos** e uma meta de doces para coletar (**15** na Fase 1, **22** na Fase 2 e **30** na Fase 3).
- O Gulosity inicia com **3 vidas** e uma barra de **energia/fome** que diminui constantemente ao longo da partida.
- **Doces coletáveis** somam pontos e recuperam energia:
  - **Bala**: +2 pts | +5% energia
  - **Chocolate**: +5 pts | +10% energia
  - **Rosquinha**: +10 pts | +15% energia
  - **Jujuba**: +25 pts | +25% energia
  - **Pirulito**: +50 pts | +50% energia
  - **Bolo (Estação de Energia)**: recupera 100% da energia (uso único).
- Ao atingir a meta de doces da fase, surge o **Doce Dourado** (+100 pts e 100% de energia). Colete-o e vá até a **Saída** para avançar de fase (ou vencer o jogo na Fase 3).
- Você perde **1 vida** se a energia zerar, se o tempo da fase acabar ou ao colidir com inimigos/projéteis. Perdendo todas as vidas, é **Game Over**.

---

## 🚧 Obstáculos e Inimigos Originais

- **Piso de Caramelo**: reduz a velocidade de movimento do Gulosity e drena sua energia cada vez mais rápido enquanto ele permanecer sobre o caramelo.
- **Piso de Gelo**: faz o Gulosity deslizar automaticamente até 2 células extras na direção do movimento.
- **Portas Temporizadas**: alternam entre abertas e fechadas a cada **4 segundos**, bloqueando a passagem quando fechadas.
- **Sorvete Sentinela**: obstáculo fixo que dispara **projéteis de gelo** em linha reta sempre que o Gulosity entra na sua linha ou coluna de alcance (tira 1 vida).
- **Cupcake Patrulheiro** *(Fases 2 e 3)*: patrulha trajetos fixos pelo mapa e tira 1 vida ao encostar no Gulosity.
- **Rocambole Perseguidor** *(Fase 3)*: detecta o Gulosity quando há linha de visão livre dentro do seu alcance e passa a persegui-lo pelo cenário (tira 1 vida).

---

## 🛠️ Tecnologias e Dependências

- **Linguagem:** C++17
- **Biblioteca Gráfica & Áudio:** [Raylib](https://www.raylib.com/)
- **Compilação:** GNU Make (`make`) & `g++`

---

## Como Executar

### 1. Instalar as dependências

#### No Ubuntu (24.04+) / Debian (12+) / Linux Mint:
```bash
sudo apt update
sudo apt install -y build-essential git libraylib-dev
```

> **Ubuntu 22.04 ou anteriores:** o pacote `libraylib-dev` não está disponível no `apt`. Instale a Raylib compilando do código-fonte:
> ```bash
> sudo apt update
> sudo apt install -y build-essential git cmake libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
> git clone --depth 1 https://github.com/raysan5/raylib.git
> cd raylib/src && make PLATFORM=PLATFORM_DESKTOP && sudo make install
> cd ../.. && rm -rf raylib
> ```

#### No Arch Linux:
```bash
sudo pacman -S base-devel git raylib
```

#### No Fedora:
```bash
sudo dnf install @development-tools git raylib-devel
```

#### No Windows 11 (via WSL / Ubuntu):
> Recomendado para evitar bloqueios do Controle Inteligente de Aplicativos do Windows.

1. Abra o **PowerShell** ou **CMD como Administrador** e instale o WSL com Ubuntu:
   ```powershell
   wsl --install
   ```
   Reinicie o computador após concluir. *(Se o Ubuntu não abrir sozinho após reiniciar, rode `wsl --install -d Ubuntu` ou `wsl --install -d Ubuntu --web-download`.)*
2. Ao abrir o **Ubuntu**, crie seu usuário e senha (no Linux a senha não aparece enquanto você digita).
3. Dentro do terminal do Ubuntu, instale as dependências e compile a Raylib:
   ```bash
   cd ~
   sudo apt update && sudo apt install -y build-essential git cmake pkg-config libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl-dev libxcursor-dev libxinerama-dev
   git clone --depth 1 https://github.com/raysan5/raylib.git
   cd raylib
   cmake -B build -DBUILD_SHARED_LIBS=ON -DBUILD_EXAMPLES=OFF
   cmake --build build -j$(nproc)
   sudo cmake --install build
   sudo ldconfig
   cd ~ && rm -rf raylib
   ```
4. Siga os passos **2** e **3** abaixo dentro do mesmo terminal do Ubuntu — a janela do jogo abrirá diretamente no Windows.  
   *(Nas próximas vezes, basta abrir o **Ubuntu** pelo Menu Iniciar e rodar `cd ~/while-GULOSO && make run`.)*

---

### 2. Clonar o repositório

```bash
git clone https://github.com/camilessaraiva/while-GULOSO.git
cd while-GULOSO
```

---

### 3. Compilar e Jogar

Para compilar e iniciar o jogo em um único comando:
```bash
make run
```

Ou, se preferir compilar e rodar manualmente:
```bash
make
./build/while_guloso
```

Para limpar os arquivos de build gerados:
```bash
make clean
```

---

## Autoria
Projeto acadêmico desenvolvido por **Camile Saraiva**, **Hayllane Damasceno** e **Luiza Abbehusen**.

- **Artes do jogo:** Luiza Abbehusen
- **Música das fases:** Camile Saraiva
