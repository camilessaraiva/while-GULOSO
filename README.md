# 🍬 while(GULOSO)

> Jogo desenvolvido em **C++** com a biblioteca **[Raylib](https://www.raylib.com/)** para a disciplina de Linguagem de Programação 1 (LP1) por estudantes da Universidade do Estado da Bahia.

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

#### No Windows (via MSYS2):
1. Baixe e instale o [MSYS2](https://www.msys2.org/).
2. Abra o terminal **MSYS2 UCRT64** (procure por `MSYS2 UCRT64` no Menu Iniciar).
3. Instale as dependências executando:
```bash
pacman -S --needed git make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```
4. Execute os passos 2 e 3 abaixo **dentro desse mesmo terminal MSYS2 UCRT64**.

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
./build/while_guloso      # Linux
./build/while_guloso.exe  # Windows (MSYS2)
```

Para limpar os arquivos de build gerados:
```bash
make clean
```

---

## Autoria
Projeto acadêmico desenvolvido por **Camile Saraiva**, **Hayllane Damasceno** e **Luiza Abbehusen**.
