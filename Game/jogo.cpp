#include "jogo.h"
#include "read_arquivo.h"
#include "desenho_cenario.h"
#include "guloso.h"
#include "obstaculos.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <sstream>

using namespace std;

static void tentarSpawnDoce(Jogo &jogo) {
    int ativos = 0;
    for (const auto &d : jogo.doces) {
        if (d.ativo) ativos++;
    }
    if (ativos >= 15) return;

    for (int tent = 0; tent < 30; tent++) {
        int l = 1 + rand() % (LINHAS - 2);
        int c = 1 + rand() % (COLUNAS - 2);

        if (jogo.faseAtual.mapa[l][c] == LIVRE && (l != jogo.guloso.linha || c != jogo.guloso.coluna)) {
            bool celOcupada = false;
            for (const auto &d : jogo.doces) {
                if (d.ativo && d.linha == l && d.coluna == c) {
                    celOcupada = true;
                    break;
                }
            }
            if (!celOcupada) {
                TipoDoce tipo = DOCE_BALA;
                if (!jogo.guloso.temDoceDourado && (jogo.guloso.docesColetados >= jogo.faseAtual.metaDoces)) {
                    bool jaTemDouradoNoMapa = false;
                    for (const auto &d : jogo.doces) {
                        if (d.ativo && d.tipo == DOCE_DOURADO) {
                            jaTemDouradoNoMapa = true;
                            break;
                        }
                    }
                    if (!jaTemDouradoNoMapa) {
                        tipo = DOCE_DOURADO;
                        if (jogo.numeroFase == 2) {
                            l = 6;
                            c = 22;
                        }
                    }
                }

                if (tipo != DOCE_DOURADO) {
                    int r = rand() % 100;
                    if (r < 45) tipo = DOCE_BALA;
                    else if (r < 70) tipo = DOCE_CHOCOLATE;
                    else if (r < 85) tipo = DOCE_ROSQUINHA;
                    else if (r < 95) tipo = DOCE_JUJUBA;
                    else tipo = DOCE_PIRULITO;
                }

                DoceItem novo;
                novo.linha = l;
                novo.coluna = c;
                novo.tipo = tipo;
                novo.ativo = true;
                jogo.doces.push_back(novo);
                break;
            }
        }
    }
}

void inicializarJogo(Jogo &jogo) {
    jogo.estado = ESTADO_MENU;
    jogo.numeroFase = 1;
    jogo.tempoFase = TEMPO_FASE_SEGUNDOS;
    jogo.timerPorta = 0.0f;
    jogo.portaAberta = true;
    jogo.timerSentinela = 0.0f;
    jogo.timerSpawnDoces = 0.0f;
    jogo.indiceCutscene = 0;
    jogo.totalCutscenes = 9;
    jogo.nomeJogador = "Jogador";
    jogo.digitandoNome = false;
    jogo.mensagemErro = "";
    jogo.deveFechar = false;
    jogo.volumeMusica = 0.35f;
    jogo.volumeMusicaFase = 0.35f;
    jogo.volumeEfeitos = 0.60f;
    jogo.tempoPressionadoBackspace = 0.0f;
    jogo.tempoRepeticaoBackspace = 0.0f;
    jogo.arrastandoMusica = false;
    jogo.arrastandoMusicaFase = false;
    jogo.arrastandoEfeitos = false;
    jogo.musicaFaseCarregada = false;
    jogo.musicaFasePausada = false;
    jogo.fonteCarregada = false;
    jogo.fontePainelCarregada = false;
    jogo.gulosoSprite = LoadTexture("Assets/images/guloso.png");
    GenTextureMipmaps(&jogo.gulosoSprite);
    SetTextureFilter(jogo.gulosoSprite, TEXTURE_FILTER_TRILINEAR); //tira o efeito pixelizado da imagem
    jogo.DoceDouradoSprite = LoadTexture("Assets/images/dourado.png");
    GenTextureMipmaps(&jogo.DoceDouradoSprite);
    SetTextureFilter(jogo.DoceDouradoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.pirulitoSprite = LoadTexture("Assets/images/pirulito.png");
    GenTextureMipmaps(&jogo.pirulitoSprite);
    SetTextureFilter(jogo.pirulitoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.balaSprite = LoadTexture("Assets/images/bala.png");
    GenTextureMipmaps(&jogo.balaSprite);
    SetTextureFilter(jogo.balaSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.chocolateSprite = LoadTexture("Assets/images/choco.png");
    GenTextureMipmaps(&jogo.chocolateSprite);
    SetTextureFilter(jogo.chocolateSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.jujubaSprite = LoadTexture("Assets/images/jujuba.png");
    GenTextureMipmaps(&jogo.jujubaSprite);
    SetTextureFilter(jogo.jujubaSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.donutSprite = LoadTexture("Assets/images/donut.png");
    GenTextureMipmaps(&jogo.donutSprite);
    SetTextureFilter(jogo.donutSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.boloSprite = LoadTexture("Assets/images/bolo.png");
    GenTextureMipmaps(&jogo.boloSprite);
    SetTextureFilter(jogo.boloSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.cupcakeInimigoSprite = LoadTexture("Assets/images/cupcakedomal.png");
    GenTextureMipmaps(&jogo.cupcakeInimigoSprite);
    SetTextureFilter(jogo.cupcakeInimigoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.sorveteInimigoSprite = LoadTexture("Assets/images/sorveteinimigo.png");
    GenTextureMipmaps(&jogo.sorveteInimigoSprite);
    SetTextureFilter(jogo.sorveteInimigoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.rocamboleInimigoSprite = LoadTexture("Assets/images/rocamboledomal.png");
    GenTextureMipmaps(&jogo.rocamboleInimigoSprite);
    SetTextureFilter(jogo.rocamboleInimigoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.geloSprite = LoadTexture("Assets/images/gelo.png");
    GenTextureMipmaps(&jogo.geloSprite);
    SetTextureFilter(jogo.geloSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.paredesSprite = LoadTexture("Assets/images/parede.png");
    GenTextureMipmaps(&jogo.paredesSprite);
    SetTextureFilter(jogo.paredesSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.chaoSprite = LoadTexture("Assets/images/chao.png");
    GenTextureMipmaps(&jogo.chaoSprite);
    SetTextureFilter(jogo.chaoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.carameloSprite = LoadTexture("Assets/images/caramelo.png");
    GenTextureMipmaps(&jogo.carameloSprite);
    SetTextureFilter(jogo.carameloSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.pisogeloSprite = LoadTexture("Assets/images/pisogelo.png");
    GenTextureMipmaps(&jogo.pisogeloSprite);
    SetTextureFilter(jogo.pisogeloSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.coracaoSprite = LoadTexture("Assets/images/coracao.png");
    GenTextureMipmaps(&jogo.coracaoSprite);
    SetTextureFilter(jogo.coracaoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.frangoSprite = LoadTexture("Assets/images/frango.png");
    GenTextureMipmaps(&jogo.frangoSprite);
    SetTextureFilter(jogo.frangoSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.portaASprite = LoadTexture("Assets/images/portaA.png");
    GenTextureMipmaps(&jogo.portaASprite);
    SetTextureFilter(jogo.portaASprite, TEXTURE_FILTER_TRILINEAR);
    jogo.portaFSprite = LoadTexture("Assets/images/portaF.png");
    GenTextureMipmaps(&jogo.portaFSprite);
    SetTextureFilter(jogo.portaFSprite, TEXTURE_FILTER_TRILINEAR);
    jogo.saidaSprite = LoadTexture("Assets/images/saida.png");
    GenTextureMipmaps(&jogo.saidaSprite);
    SetTextureFilter(jogo.saidaSprite, TEXTURE_FILTER_TRILINEAR);
    for (int i = 0; i < 7; i++) {
        const char *caminho = TextFormat("Assets/images/cutscene/cena %02d.png", i + 1);
        jogo.cutsceneSprites[i] = LoadTexture(caminho);
        GenTextureMipmaps(&jogo.cutsceneSprites[i]);
        SetTextureFilter(jogo.cutsceneSprites[i], TEXTURE_FILTER_TRILINEAR);
    }


    if (FileExists("Assets/sounds/click.wav")) {
        jogo.somClick = LoadSound("Assets/sounds/click.wav");
        SetSoundVolume(jogo.somClick, jogo.volumeEfeitos);
        jogo.somCarregado = true;
    } else if (FileExists("click.wav")) {
        jogo.somClick = LoadSound("click.wav");
        SetSoundVolume(jogo.somClick, jogo.volumeEfeitos);
        jogo.somCarregado = true;
    }

    if (FileExists("Assets/sounds/musica_menu.wav")) {
        jogo.musicaMenu = LoadMusicStream("Assets/sounds/musica_menu.wav");
        SetMusicVolume(jogo.musicaMenu, jogo.volumeMusica);
        jogo.musicaCarregada = true;
    } else if (FileExists("musica_menu.wav")) {
        jogo.musicaMenu = LoadMusicStream("musica_menu.wav");
        SetMusicVolume(jogo.musicaMenu, jogo.volumeMusica);
        jogo.musicaCarregada = true;
    }

    if (FileExists("Assets/sounds/musica_fases.wav")) {
        jogo.musicaFase = LoadMusicStream("Assets/sounds/musica_fases.wav");
        jogo.musicaFase.looping = true;
        SetMusicVolume(jogo.musicaFase, jogo.volumeMusicaFase);
        jogo.musicaFaseCarregada = true;
    } else if (FileExists("musica_fases.wav")) {
        jogo.musicaFase = LoadMusicStream("musica_fases.wav");
        jogo.musicaFase.looping = true;
        SetMusicVolume(jogo.musicaFase, jogo.volumeMusicaFase);
        jogo.musicaFaseCarregada = true;
    }

    const char *caracteres = " !\"#$%&'()*+,-./0123456789:;<=>?@"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`"
        "abcdefghijklmnopqrstuvwxyz{|}~"
        "ÁÀÂÃÄÉÈÊËÍÌÎÏÓÒÔÕÖÚÙÛÜÇ"
        "áàâãäéèêëíìîïóòôõöúùûüç"
        "★";
        
    int qtdCodepoints = 0;
    int *codepoints = LoadCodepoints(caracteres, &qtdCodepoints);

    if (FileExists("Assets/fonts/bubble-brush.ttf")) {
        jogo.fonteJogo = LoadFontEx("Assets/fonts/bubble-brush.ttf", 64, codepoints, qtdCodepoints);
        SetTextureFilter(jogo.fonteJogo.texture, TEXTURE_FILTER_BILINEAR);
        jogo.fonteCarregada = true;
    }else {
        jogo.fonteJogo = GetFontDefault();
        jogo.fonteCarregada = false;
    }

    jogo.fundoMenuCarregado = false;
    if (FileExists("Assets/images/fundo_menu.png")) {
        jogo.fundoMenuSprite = LoadTexture("Assets/images/fundo_menu.png");
        GenTextureMipmaps(&jogo.fundoMenuSprite);
        SetTextureFilter(jogo.fundoMenuSprite, TEXTURE_FILTER_TRILINEAR);
        jogo.fundoMenuCarregado = true;
    }

    jogo.fontePainel = jogo.fonteJogo;
    jogo.fontePainelCarregada = false;

    UnloadCodepoints(codepoints);

    jogo.scrollRegras = 0.0f;
    jogo.estadoAnteriorRegras = ESTADO_MENU;
    jogo.linhasRegras.clear();
    string textoRegras;
    if (lerTextoArquivo("regras.txt", textoRegras)) {
        istringstream ss(textoRegras);
        string linha;
        while (getline(ss, linha)) {
            if (!linha.empty() && linha.back() == '\r') {
                linha.pop_back();
            }
            jogo.linhasRegras.push_back(linha);
        }
    } else {
        jogo.linhasRegras.push_back("Erro ao ler o arquivo de regras.");
    }

    srand((unsigned int)time(NULL));
}

static void tocarClick(const Jogo &jogo) {
    if (jogo.somCarregado) {
        SetSoundVolume(jogo.somClick, jogo.volumeEfeitos);
        PlaySound(jogo.somClick);
    }
}

void finalizarJogo(Jogo &jogo) {
    if (jogo.somCarregado) {
        UnloadSound(jogo.somClick);
        jogo.somCarregado = false;
    }
    if (jogo.musicaCarregada) {
        UnloadMusicStream(jogo.musicaMenu);
        jogo.musicaCarregada = false;
    }
    if (jogo.musicaFaseCarregada) {
        UnloadMusicStream(jogo.musicaFase);
        jogo.musicaFaseCarregada = false;
    }
    if (jogo.fonteCarregada) {
    UnloadFont(jogo.fonteJogo);
    jogo.fonteCarregada = false;
    }

    if (jogo.fontePainelCarregada) {
        UnloadFont(jogo.fontePainel);
        jogo.fontePainelCarregada = false;
    }

    UnloadTexture(jogo.gulosoSprite);
    UnloadTexture(jogo.DoceDouradoSprite);
    UnloadTexture(jogo.pirulitoSprite);
    UnloadTexture(jogo.balaSprite);
    UnloadTexture(jogo.chocolateSprite);
    UnloadTexture(jogo.jujubaSprite);
    UnloadTexture(jogo.donutSprite);
    UnloadTexture(jogo.boloSprite);
    UnloadTexture(jogo.cupcakeInimigoSprite);
    UnloadTexture(jogo.sorveteInimigoSprite);
    UnloadTexture(jogo.rocamboleInimigoSprite);
    UnloadTexture(jogo.geloSprite);
    UnloadTexture(jogo.paredesSprite);
    UnloadTexture(jogo.chaoSprite);
    UnloadTexture(jogo.carameloSprite);
    UnloadTexture(jogo.pisogeloSprite);
    UnloadTexture(jogo.coracaoSprite);
    UnloadTexture(jogo.frangoSprite);
    UnloadTexture(jogo.portaASprite);
    UnloadTexture(jogo.portaFSprite);
    UnloadTexture(jogo.saidaSprite);
    for (int i = 0; i < 7; i++) {
        UnloadTexture(jogo.cutsceneSprites[i]);
    }

    if (jogo.fundoMenuCarregado) {
        UnloadTexture(jogo.fundoMenuSprite);
        jogo.fundoMenuCarregado = false;
    }

}

void iniciarFase(Jogo &jogo, int faseNum) {
    jogo.numeroFase = faseNum;
    string arq = "fase" + to_string(faseNum) + ".txt";
    string erro;

    if (!carregarFase(arq, jogo.faseAtual, erro)) {
        jogo.mensagemErro = erro;
        jogo.estado = ESTADO_MENU;
        return;
    }

    if (faseNum == 1) {
        jogo.faseAtual.metaDoces = 15;
        iniciarGuloso(jogo.guloso, jogo.faseAtual);
    } else {
        reiniciarPosicao(jogo.guloso, jogo.faseAtual);
        jogo.guloso.docesColetados = 0;
        jogo.guloso.temDoceDourado = false;
        if (faseNum == 2) jogo.faseAtual.metaDoces = 22;
        else if (faseNum == 3) jogo.faseAtual.metaDoces = 30;
    }

    jogo.tempoFase = TEMPO_FASE_SEGUNDOS;
    jogo.timerPorta = 0.0f;
    jogo.portaAberta = true;
    jogo.timerSentinela = 0.0f;
    jogo.timerSpawnDoces = 0.0f;
    jogo.doces.clear();

    inicializarInimigos(faseNum, jogo.inimigos);
    inicializarSentinelasEProjeteis(jogo.faseAtual, jogo.projeteis);

    for (int i = 0; i < 8; i++) {
        tentarSpawnDoce(jogo);
    }

    if (jogo.musicaFaseCarregada) {
        StopMusicStream(jogo.musicaFase);
        PlayMusicStream(jogo.musicaFase);
        jogo.musicaFasePausada = false;
    }

    jogo.estado = ESTADO_JOGANDO;
}

void atualizarJogo(Jogo &jogo, float dt) {
    if (jogo.musicaCarregada) {
        bool noMenuGeral = (jogo.estado == ESTADO_MENU || jogo.estado == ESTADO_REGRAS || jogo.estado == ESTADO_RANKING || jogo.estado == ESTADO_CONFIGURACOES);
        if (noMenuGeral) {
            if (!IsMusicStreamPlaying(jogo.musicaMenu)) {
                PlayMusicStream(jogo.musicaMenu);
            }
            UpdateMusicStream(jogo.musicaMenu);
        } else {
            if (IsMusicStreamPlaying(jogo.musicaMenu)) {
                StopMusicStream(jogo.musicaMenu);
            }
        }
    }

    if (jogo.musicaFaseCarregada) {
        if (jogo.estado == ESTADO_JOGANDO) {
            if (jogo.musicaFasePausada) {
                ResumeMusicStream(jogo.musicaFase);
                jogo.musicaFasePausada = false;
            } else if (!IsMusicStreamPlaying(jogo.musicaFase)) {
                PlayMusicStream(jogo.musicaFase);
            }
            UpdateMusicStream(jogo.musicaFase);
        } else if (jogo.estado == ESTADO_PAUSA) {
            if (IsMusicStreamPlaying(jogo.musicaFase)) {
                PauseMusicStream(jogo.musicaFase);
                jogo.musicaFasePausada = true;
            }
        } else {
            if (IsMusicStreamPlaying(jogo.musicaFase) || jogo.musicaFasePausada) {
                StopMusicStream(jogo.musicaFase);
                jogo.musicaFasePausada = false;
            }
        }
    }

    if (jogo.estado == ESTADO_MENU) {
        Vector2 mouse = GetMousePosition();
        int baseY = (ALTURA_JANELA - 720) / 2;
        int cx = (LARGURA_JANELA - 520) / 2;
        int caixaY = baseY + 190;
        int bx = (LARGURA_JANELA - 320) / 2;
        int yIni = baseY + 285;
        int passo = 74;
        Rectangle caixaTexto = {(float)cx, (float)caixaY, 520.0f, 60.0f};

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, caixaTexto)) {
                jogo.digitandoNome = true;
                if (jogo.nomeJogador == "Jogador") {
                    jogo.nomeJogador = "";
                }
            } else {
                jogo.digitandoNome = false;
            }
        }

        if (jogo.digitandoNome) {
            bool teclaApagar = IsKeyDown(KEY_BACKSPACE) || IsKeyDown(KEY_DELETE);
            if (teclaApagar) {
                if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_DELETE)) {
                    if (!jogo.nomeJogador.empty()) jogo.nomeJogador.pop_back();
                    jogo.tempoPressionadoBackspace = 0.0f;
                    jogo.tempoRepeticaoBackspace = 0.0f;
                } else {
                    jogo.tempoPressionadoBackspace += dt;
                    if (jogo.tempoPressionadoBackspace >= 0.35f) {
                        jogo.tempoRepeticaoBackspace += dt;
                        if (jogo.tempoRepeticaoBackspace >= 0.04f) {
                            if (!jogo.nomeJogador.empty()) jogo.nomeJogador.pop_back();
                            jogo.tempoRepeticaoBackspace = 0.0f;
                        }
                    }
                }
            } else {
                jogo.tempoPressionadoBackspace = 0.0f;
                jogo.tempoRepeticaoBackspace = 0.0f;
            }

            int key = GetCharPressed();
            while (key > 0) {
                if ((key >= 32) && (key <= 125) && (jogo.nomeJogador.size() < 25)) {
                    jogo.nomeJogador += (char)key;
                }
                key = GetCharPressed();
            }
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)yIni, 320.0f, 56.0f})) {
                tocarClick(jogo);
                if (jogo.nomeJogador.empty()) jogo.nomeJogador = "Jogador";
                jogo.estado = ESTADO_PERGUNTA_PRIMEIRA_VEZ;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)(yIni + passo), 320.0f, 56.0f})) {
                tocarClick(jogo);
                jogo.estado = ESTADO_CONFIGURACOES;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)(yIni + 2 * passo), 320.0f, 56.0f})) {
                tocarClick(jogo);
                jogo.scrollRegras = 0.0f;
                jogo.estadoAnteriorRegras = ESTADO_MENU;
                jogo.estado = ESTADO_REGRAS;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)(yIni + 3 * passo), 320.0f, 56.0f})) {
                tocarClick(jogo);
                jogo.estado = ESTADO_RANKING;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)(yIni + 4 * passo), 320.0f, 56.0f})) {
                tocarClick(jogo);
                jogo.deveFechar = true;
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_CONFIGURACOES) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            tocarClick(jogo);
            jogo.arrastandoMusica = false;
            jogo.arrastandoMusicaFase = false;
            jogo.arrastandoEfeitos = false;
            jogo.estado = ESTADO_MENU;
            return;
        }

        int cx = (LARGURA_JANELA - 600) / 2;
        int cy = 120;
        int sx = cx + 80;
        int bx = (LARGURA_JANELA - 200) / 2;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)sx - 10, (float)cy + 65, 360, 42})) {
                jogo.arrastandoMusica = true;
                float v = (mouse.x - sx) / 340.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeMusica = v;
                if (jogo.musicaCarregada) SetMusicVolume(jogo.musicaMenu, jogo.volumeMusica);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)sx - 10, (float)cy + 165, 360, 42})) {
                jogo.arrastandoMusicaFase = true;
                float v = (mouse.x - sx) / 340.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeMusicaFase = v;
                if (jogo.musicaFaseCarregada) SetMusicVolume(jogo.musicaFase, jogo.volumeMusicaFase);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)sx - 10, (float)cy + 265, 360, 42})) {
                jogo.arrastandoEfeitos = true;
                float v = (mouse.x - sx) / 340.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeEfeitos = v;
                if (jogo.somCarregado) SetSoundVolume(jogo.somClick, jogo.volumeEfeitos);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)cy + 365, 200, 42})) {
                tocarClick(jogo);
                jogo.arrastandoMusica = false;
                jogo.arrastandoMusicaFase = false;
                jogo.arrastandoEfeitos = false;
                jogo.estado = ESTADO_MENU;
                return;
            }
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            if (jogo.arrastandoMusica) {
                float v = (mouse.x - sx) / 340.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeMusica = v;
                if (jogo.musicaCarregada) SetMusicVolume(jogo.musicaMenu, jogo.volumeMusica);
            } else if (jogo.arrastandoMusicaFase) {
                float v = (mouse.x - sx) / 340.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeMusicaFase = v;
                if (jogo.musicaFaseCarregada) SetMusicVolume(jogo.musicaFase, jogo.volumeMusicaFase);
            } else if (jogo.arrastandoEfeitos) {
                float v = (mouse.x - sx) / 340.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeEfeitos = v;
                if (jogo.somCarregado) SetSoundVolume(jogo.somClick, jogo.volumeEfeitos);
            }
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            jogo.arrastandoMusica = false;
            jogo.arrastandoMusicaFase = false;
            jogo.arrastandoEfeitos = false;
        }
        return;
    }

    if (jogo.estado == ESTADO_PERGUNTA_PRIMEIRA_VEZ) {
        int boxH = 400;
        int cy = (ALTURA_JANELA - boxH) / 2;
        int bSimX = (LARGURA_JANELA - 520) / 2;
        int bNaoX = bSimX + 300;
        int by = cy + 225;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)bSimX, (float)by, 220, 72})) {
                tocarClick(jogo);
                jogo.indiceCutscene = 0;
                jogo.estado = ESTADO_CUTSCENE;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bNaoX, (float)by, 220, 72})) {
                tocarClick(jogo);
                iniciarFase(jogo, 1);
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_CUTSCENE) {
        bool interagiuMouse = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
                              IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) ||
                              IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE);
        bool interagiuTecla = false;
        while (GetKeyPressed() != 0) {
            interagiuTecla = true;
        }

        if (interagiuMouse || interagiuTecla) {
            tocarClick(jogo);
            jogo.indiceCutscene++;
            if (jogo.indiceCutscene >= jogo.totalCutscenes) {
                jogo.estado = ESTADO_TUTORIAL;
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_TUTORIAL) {
        int boxH = 700;
        int cy = (ALTURA_JANELA - boxH) / 2;
        int bx = (LARGURA_JANELA - 280) / 2;
        int by = cy + boxH - 95;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)by, 280.0f, 58.0f})) {
                tocarClick(jogo);
                iniciarFase(jogo, 1);
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_REGRAS) {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_R)) {
            tocarClick(jogo);
            jogo.estado= jogo.estadoAnteriorRegras;
            return;
        }

        float roda = GetMouseWheelMove();
        if (roda != 0.0f) jogo.scrollRegras -= roda * 45.0f;
        if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) jogo.scrollRegras += 320.0f * dt;
        if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) jogo.scrollRegras -= 320.0f * dt;

        int boxH = 680;
        float alturaConteudo = jogo.linhasRegras.size() * 34.0f + 40.0f;
        float maxScroll = alturaConteudo - (float)(boxH - 20);
        if (maxScroll < 0.0f) maxScroll = 0.0f;
        if (jogo.scrollRegras < 0.0f) jogo.scrollRegras = 0.0f;
        if (jogo.scrollRegras > maxScroll) jogo.scrollRegras = maxScroll;

        int bx = (LARGURA_JANELA - 260) / 2;
        int by = 120 + boxH + 45;
        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)by, 260.0f, 54.0f})) {
                tocarClick(jogo);
                jogo.estado = jogo.estadoAnteriorRegras;
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_RANKING) {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
            tocarClick(jogo);
            jogo.estado = ESTADO_MENU;
            return;
        }

        int bx = (LARGURA_JANELA - 260) / 2;
        int by = 120 + 650 + 45;
        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)by, 260.0f, 54.0f})) {
                tocarClick(jogo);
                jogo.estado = ESTADO_MENU;
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_VITORIA) {
        if (IsKeyPressed(KEY_R)) {
            tocarClick(jogo);
            iniciarFase(jogo, jogo.numeroFase);
            return;
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
            tocarClick(jogo);
            jogo.estado = ESTADO_RANKING;
            return;
        }

        int boardW = COLUNAS * TAM_CELULA;
        int b1X = (boardW - 310) / 2;
        int b2X = b1X + 170;
        int by = (ALTURA_JANELA - 180) / 2 + 115;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)b1X, (float)by, 140, 45})) {
                tocarClick(jogo);
                iniciarFase(jogo, jogo.numeroFase);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)b2X, (float)by, 140, 45})) {
                tocarClick(jogo);
                jogo.estado = ESTADO_RANKING;
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_GAME_OVER) {
        if (IsKeyPressed(KEY_R)) {
            tocarClick(jogo);
            jogo.guloso.vidas = VIDAS_INICIAIS;
            iniciarFase(jogo, jogo.numeroFase);
            return;
        }
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
            tocarClick(jogo);
            jogo.estado = ESTADO_MENU;
            return;
        }

        int boardW = COLUNAS * TAM_CELULA;
        int b1X = (boardW - 310) / 2;
        int b2X = b1X + 170;
        int by = (ALTURA_JANELA - 180) / 2 + 115;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)b1X, (float)by, 140, 45})) {
                tocarClick(jogo);
                jogo.guloso.vidas = VIDAS_INICIAIS;
                iniciarFase(jogo, jogo.numeroFase);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)b2X, (float)by, 140, 45})) {
                tocarClick(jogo);
                jogo.estado = ESTADO_MENU;
            }
        }
        return;
    }

    if (jogo.estado == ESTADO_PAUSA) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            tocarClick(jogo);
            jogo.arrastandoMusicaFase = false;
            jogo.estado = ESTADO_JOGANDO;
            return;
        }

        int cx = (LARGURA_JANELA - 380) / 2;
        int cy = (ALTURA_JANELA - 430) / 2;
        int sx = cx + 45;
        int bx = (LARGURA_JANELA - 220) / 2;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (CheckCollisionPointRec(mouse, (Rectangle){(float)sx - 10, (float)cy + 95, 250, 40})) {
                jogo.arrastandoMusicaFase = true;
                float v = (mouse.x - sx) / 230.0f;
                if (v < 0.0f) v = 0.0f;
                if (v > 1.0f) v = 1.0f;
                jogo.volumeMusicaFase = v;
                if (jogo.musicaFaseCarregada) SetMusicVolume(jogo.musicaFase, jogo.volumeMusicaFase);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)cy + 155, 220, 45})) {
                tocarClick(jogo);
                jogo.arrastandoMusicaFase = false;
                jogo.estado = ESTADO_JOGANDO;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)cy + 215, 220, 45})) {
                tocarClick(jogo);
                jogo.arrastandoMusicaFase = false;
                iniciarFase(jogo, jogo.numeroFase);
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)cy + 275, 220, 45})) {
                tocarClick(jogo);
                jogo.arrastandoMusicaFase = false;
                jogo.estado = ESTADO_MENU;
            } else if (CheckCollisionPointRec(mouse, (Rectangle){(float)bx, (float)cy + 335, 220, 45})) {
                tocarClick(jogo);
                jogo.arrastandoMusicaFase = false;
                jogo.deveFechar = true;
            }
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && jogo.arrastandoMusicaFase) {
            float v = (mouse.x - sx) / 230.0f;
            if (v < 0.0f) v = 0.0f;
            if (v > 1.0f) v = 1.0f;
            jogo.volumeMusicaFase = v;
            if (jogo.musicaFaseCarregada) SetMusicVolume(jogo.musicaFase, jogo.volumeMusicaFase);
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            jogo.arrastandoMusicaFase = false;
        }
        return;
    }

    if (jogo.estado != ESTADO_JOGANDO) return;

    if (IsKeyPressed(KEY_ESCAPE)) {
        jogo.estado = ESTADO_PAUSA;
        return;
    }

    if (IsKeyPressed(KEY_R)) {
        tocarClick(jogo);
        jogo.scrollRegras = 0.0f;
        jogo.estadoAnteriorRegras = ESTADO_JOGANDO;
        jogo.estado = ESTADO_REGRAS;
        return;
    }

    jogo.tempoFase -= dt;
    if (jogo.tempoFase <= 0.0f) {
        jogo.guloso.vidas--;
        if (jogo.guloso.vidas <= 0) {
            registrarResultadoJogador(jogo.nomeJogador, false, jogo.guloso.pontos, jogo.numeroFase - 1);
            jogo.estado = ESTADO_GAME_OVER;
            return;
        } else {
            jogo.tempoFase = TEMPO_FASE_SEGUNDOS;
            reiniciarPosicao(jogo.guloso, jogo.faseAtual);
        }
    }

    jogo.timerPorta += dt;
    if (jogo.timerPorta >= 4.0f) {
        jogo.timerPorta = 0.0f;
        jogo.portaAberta = !jogo.portaAberta;
    }

    bool noCaramelo = (jogo.faseAtual.mapa[jogo.guloso.linha][jogo.guloso.coluna] == CAMPO_ELETRICO);
    if (noCaramelo) {
        jogo.guloso.tempoNoCaramelo += dt;
        float taxaDreno = 6.0f + (jogo.guloso.tempoNoCaramelo * 3.5f);
        if (taxaDreno > 20.0f) taxaDreno = 20.0f;
        jogo.guloso.energia -= taxaDreno * dt;
    } else {
        jogo.guloso.tempoNoCaramelo = 0.0f;
        jogo.guloso.energia -= 1.8f * dt;
    }

    if (jogo.guloso.energia <= 0.0f) {
        jogo.guloso.vidas--;
        jogo.guloso.energia = (float)ENERGIA_MAXIMA;
        jogo.guloso.tempoInvulneravel = 1.6f;
        if (jogo.guloso.vidas <= 0) {
            registrarResultadoJogador(jogo.nomeJogador, false, jogo.guloso.pontos, jogo.numeroFase - 1);
            jogo.estado = ESTADO_GAME_OVER;
            return;
        }
    }

    if (jogo.guloso.tempoInvulneravel > 0.0f) {
        jogo.guloso.tempoInvulneravel -= dt;
    }

    if (jogo.guloso.delayMovimento > 0.0f) {
        jogo.guloso.delayMovimento -= dt;
    }

    int dir = lerDirecaoTeclado();
    if (dir != -1 && jogo.guloso.delayMovimento <= 0.0f) {
        int lAnt = jogo.guloso.linha;
        int cAnt = jogo.guloso.coluna;

        if (moverGuloso(jogo.guloso, jogo.faseAtual, dir)) {
            if (jogo.faseAtual.mapa[jogo.guloso.linha][jogo.guloso.coluna] == OBS_INTER && !jogo.portaAberta) {
                jogo.guloso.linha = lAnt;
                jogo.guloso.coluna = cAnt;
            } else {
                aplicarObstaculos(jogo.guloso, jogo.faseAtual, dir, jogo.portaAberta);
                jogo.guloso.delayMovimento = noCaramelo ? 0.22f : 0.09f;
            }
        }
    }

    for (auto &d : jogo.doces) {
        if (!d.ativo) continue;
        if (d.linha == jogo.guloso.linha && d.coluna == jogo.guloso.coluna) {
            d.ativo = false;
            jogo.guloso.docesColetados++;

            if (d.tipo == DOCE_BALA) {
                jogo.guloso.pontos += 2;
                jogo.guloso.energia = min((float)ENERGIA_MAXIMA, jogo.guloso.energia + 5.0f);
            } else if (d.tipo == DOCE_CHOCOLATE) {
                jogo.guloso.pontos += 5;
                jogo.guloso.energia = min((float)ENERGIA_MAXIMA, jogo.guloso.energia + 10.0f);
            } else if (d.tipo == DOCE_ROSQUINHA) {
                jogo.guloso.pontos += 10;
                jogo.guloso.energia = min((float)ENERGIA_MAXIMA, jogo.guloso.energia + 15.0f);
            } else if (d.tipo == DOCE_JUJUBA) {
                jogo.guloso.pontos += 25;
                jogo.guloso.energia = min((float)ENERGIA_MAXIMA, jogo.guloso.energia + 25.0f);
            } else if (d.tipo == DOCE_PIRULITO) {
                jogo.guloso.pontos += 50;
                jogo.guloso.energia = min((float)ENERGIA_MAXIMA, jogo.guloso.energia + 50.0f);
            } else if (d.tipo == DOCE_DOURADO) {
                jogo.guloso.pontos += 100;
                jogo.guloso.energia = (float)ENERGIA_MAXIMA;
                jogo.guloso.temDoceDourado = true;
            }
        }
    }

    jogo.timerSpawnDoces += dt;
    if (jogo.timerSpawnDoces >= 2.2f) {
        jogo.timerSpawnDoces = 0.0f;
        tentarSpawnDoce(jogo);
    }

    atualizarInimigos(jogo.inimigos, jogo.faseAtual, jogo.guloso, dt);
    atualizarSentinelasEProjeteis(jogo.faseAtual, jogo.guloso, jogo.projeteis, dt, jogo.timerSentinela);

    if (verificarColisoesInimigos(jogo.guloso, jogo.inimigos, jogo.projeteis)) {
        if (jogo.guloso.vidas <= 0) {
            registrarResultadoJogador(jogo.nomeJogador, false, jogo.guloso.pontos, jogo.numeroFase - 1);
            jogo.estado = ESTADO_GAME_OVER;
            return;
        }
    }

    if (jogo.faseAtual.mapa[jogo.guloso.linha][jogo.guloso.coluna] == SAIDA) {
        if (jogo.guloso.temDoceDourado) {
            if (jogo.numeroFase < NUM_FASES) {
                iniciarFase(jogo, jogo.numeroFase + 1);
            } else {
                registrarResultadoJogador(jogo.nomeJogador, true, jogo.guloso.pontos, NUM_FASES);
                jogo.estado = ESTADO_VITORIA;
            }
        }
    }
}

static void desenharTextoCentralizado(const Font &fonte, const char *texto, int y, int tamanho, Color cor) {
    int larguraTexto = medirTexto(fonte, texto, tamanho);
    desenharTexto(fonte, texto, (LARGURA_JANELA - larguraTexto) / 2, y, tamanho, cor);
}

static void desenharFundoJogo(const Jogo &jogo) {
    ClearBackground((Color){30, 20, 35, 255});
    if (jogo.fundoMenuCarregado) {
        Rectangle origem = {0.0f, 0.0f, (float)jogo.fundoMenuSprite.width, (float)jogo.fundoMenuSprite.height};
        Rectangle destino = {0.0f, 0.0f, (float)LARGURA_JANELA, (float)ALTURA_JANELA};
        DrawTexturePro(jogo.fundoMenuSprite, origem, destino, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        DrawRectangle(0, 0, LARGURA_JANELA, ALTURA_JANELA, (Color){30, 20, 35, 200});
    }  

}

void desenharJogo(const Jogo &jogo) {
    if (jogo.estado == ESTADO_MENU) {
        desenharFundoJogo(jogo);
        int baseY = (ALTURA_JANELA - 720) / 2;
        int cx = (LARGURA_JANELA - 520) / 2;
        int caixaY = baseY + 190;
        int bx = (LARGURA_JANELA - 320) / 2;
        int yIni = baseY + 285;
        int passo = 74;

        desenharTextoCentralizado(jogo.fonteJogo, "WHILE (GULOSO)",baseY, 76, (Color){255, 182, 193, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "Evite o fim do mundo e coma todos os doces malvados!", baseY + 95,28, (Color){255, 205, 220, 255});

        desenharTextoCentralizado(jogo.fonteJogo, "Nome do Jogador: (clique para digitar)", baseY + 155, 22, (Color){245, 220, 235, 255});

        DrawRectangle(cx, caixaY, 520, 60, (Color){50, 35, 55, 255});
        Color corBordaCaixa = jogo.digitandoNome ? (Color){255, 182, 193, 255} : (Color){200, 150, 180, 255};
        DrawRectangleLines(cx, caixaY, 520, 60, corBordaCaixa);

        string textoExibido = jogo.nomeJogador;
        if (jogo.digitandoNome && ((int)(GetTime() * 2) % 2 == 0)) {
            textoExibido += "|";
        }
        desenharTexto(jogo.fonteJogo, textoExibido.c_str(), cx + 20, caixaY + 16, 28, (Color){255, 240, 180, 255});

        DrawRectangle(bx, yIni, 320, 56, (Color){115, 185, 135, 255});
        DrawRectangleLines(bx, yIni, 320, 56, (Color){220, 245, 230, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "INICIAR", yIni + 15, 26, WHITE);

        DrawRectangle(bx, yIni + passo, 320, 56, (Color){160, 140, 200, 255});
        DrawRectangleLines(bx, yIni + passo, 320, 56, (Color){235, 225, 255, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "CONFIGURAÇÕES", yIni + passo + 15, 26, WHITE);

        DrawRectangle(bx, yIni + 2 * passo, 320, 56, (Color){110, 150, 200, 255});
        DrawRectangleLines(bx, yIni + 2 * passo, 320, 56, (Color){220, 235, 250, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "REGRAS", yIni + 2 * passo + 15, 26, WHITE);

        DrawRectangle(bx, yIni + 3 * passo, 320, 56, (Color){215, 160, 100, 255});
        DrawRectangleLines(bx, yIni + 3 * passo, 320, 56, (Color){255, 240, 220, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "RANKING", yIni + 3 * passo + 15, 26, WHITE);

        DrawRectangle(bx, yIni + 4 * passo, 320, 56, (Color){215, 110, 110, 255});
        DrawRectangleLines(bx, yIni + 4 * passo, 320, 56, (Color){255, 225, 225, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "SAIR", yIni + 4 * passo + 15, 26, WHITE);

        if (!jogo.mensagemErro.empty()) {
            desenharTextoCentralizado(jogo.fonteJogo, jogo.mensagemErro.c_str(), yIni + 5 * passo + 10, 22, RED);
        }
        return;
    }

    if (jogo.estado == ESTADO_CONFIGURACOES) {
        desenharFundoJogo(jogo);
        int titW = medirTexto(jogo.fonteJogo, "CONFIGURAÇÕES", 32);
        desenharTexto(jogo.fonteJogo, "CONFIGURAÇÕES", (LARGURA_JANELA - titW) / 2, 55, 32, (Color){255, 182, 193, 255});

        int cx = (LARGURA_JANELA - 600) / 2;
        int cy = 120;
        int sx = cx + 80;
        int bx = (LARGURA_JANELA - 200) / 2;

        DrawRectangle(cx, cy, 600, 435, (Color){45, 32, 50, 255});
        DrawRectangleLines(cx, cy, 600, 435, (Color){200, 160, 210, 255});

        desenharTexto(jogo.fonteJogo, "Volume da Música (Menu):", sx, cy + 40, 20, WHITE);
        DrawRectangle(sx, cy + 75, 340, 22, (Color){70, 55, 80, 255});
        DrawRectangle(sx, cy + 75, (int)(340.0f * jogo.volumeMusica), 22, (Color){255, 182, 193, 255});
        DrawRectangleLines(sx, cy + 75, 340, 22, WHITE);
        DrawCircle(sx + (int)(340.0f * jogo.volumeMusica), cy + 86, 12, (Color){255, 220, 235, 255});
        desenharTexto(jogo.fonteJogo, TextFormat("%d%%", (int)(jogo.volumeMusica * 100.0f + 0.5f)), sx + 355, cy + 76, 19, (Color){255, 240, 180, 255});

        desenharTexto(jogo.fonteJogo, "Volume da Música (Fases):", sx, cy + 140, 20, WHITE);
        DrawRectangle(sx, cy + 175, 340, 22, (Color){70, 55, 80, 255});
        DrawRectangle(sx, cy + 175, (int)(340.0f * jogo.volumeMusicaFase), 22, (Color){170, 235, 190, 255});
        DrawRectangleLines(sx, cy + 175, 340, 22, WHITE);
        DrawCircle(sx + (int)(340.0f * jogo.volumeMusicaFase), cy + 186, 12, (Color){220, 255, 230, 255});
        desenharTexto(jogo.fonteJogo, TextFormat("%d%%", (int)(jogo.volumeMusicaFase * 100.0f + 0.5f)), sx + 355, cy + 176, 19, (Color){255, 240, 180, 255});

        desenharTexto(jogo.fonteJogo, "Volume dos Efeitos:", sx, cy + 240, 20, WHITE);
        DrawRectangle(sx, cy + 275, 340, 22, (Color){70, 55, 80, 255});
        DrawRectangle(sx, cy + 275, (int)(340.0f * jogo.volumeEfeitos), 22, (Color){160, 200, 255, 255});
        DrawRectangleLines(sx, cy + 275, 340, 22, WHITE);
        DrawCircle(sx + (int)(340.0f * jogo.volumeEfeitos), cy + 286, 12, (Color){220, 235, 255, 255});
        desenharTexto(jogo.fonteJogo, TextFormat("%d%%", (int)(jogo.volumeEfeitos * 100.0f + 0.5f)), sx + 355, cy + 276, 19, (Color){255, 240, 180, 255});

        DrawRectangle(bx, cy + 365, 200, 42, (Color){110, 150, 200, 255});
        DrawRectangleLines(bx, cy + 365, 200, 42, (Color){220, 235, 250, 255});
        int tVoltar = medirTexto(jogo.fonteJogo, "VOLTAR", 19);
        desenharTexto(jogo.fonteJogo, "VOLTAR", bx + (200 - tVoltar) / 2, cy + 376, 19, WHITE);
        return;
    }

    if (jogo.estado == ESTADO_PERGUNTA_PRIMEIRA_VEZ) {
        desenharFundoJogo(jogo);
        int boxW = 860;
        int boxH = 400;
        int cx = (LARGURA_JANELA - boxW) / 2;
        int cy = (ALTURA_JANELA - boxH) / 2;
        int bSimX = (LARGURA_JANELA - 520) / 2;
        int bNaoX = bSimX + 300;
        int by = cy + 225;

        DrawRectangle(cx, cy, boxW, boxH, (Color){50, 35, 55, 255});
        DrawRectangleLines(cx, cy, boxW, boxH, (Color){255, 182, 193, 255});

        int tw = medirTexto(jogo.fonteJogo, "É sua primeira vez jogando?", 40);
        desenharTexto(jogo.fonteJogo, "É sua primeira vez jogando?", (LARGURA_JANELA - tw) / 2, cy + 95, 40, WHITE);

        DrawRectangle(bSimX, by, 220, 72, (Color){115, 185, 135, 255});
        DrawRectangleLines(bSimX, by, 220, 72, (Color){220, 245, 230, 255});
        int tSim = medirTexto(jogo.fonteJogo, "SIM!", 32);
        desenharTexto(jogo.fonteJogo, "SIM!", bSimX + (220 - tSim) / 2, by + 20, 32, WHITE);

        DrawRectangle(bNaoX, by, 220, 72, (Color){215, 110, 110, 255});
        DrawRectangleLines(bNaoX, by, 220, 72, (Color){255, 225, 225, 255});
        int tNao = medirTexto(jogo.fonteJogo, "NÃO!", 32);
        desenharTexto(jogo.fonteJogo, "NÃO!", bNaoX + (220 - tNao) / 2, by + 20, 32, WHITE);
        return;
    }

    if (jogo.estado == ESTADO_CUTSCENE) {
        desenharFundoJogo(jogo);

        int boxW = 1040;
        int boxH = 820;
        int cx = (LARGURA_JANELA - boxW) / 2;
        int cy = (ALTURA_JANELA - boxH) / 2;
        int bx = cx + boxW - 90 - 40;
        int by = cy + boxH - 50 - 18;
        int centerX = LARGURA_JANELA / 2;

        DrawRectangle(cx, cy, boxW, boxH, (Color){45, 32, 50, 255});
        DrawRectangleLines(cx, cy, boxW, boxH, (Color){200, 160, 210, 255});

        const char *tit = TextFormat("HISTÓRIA - PARTE %d DE %d", jogo.indiceCutscene + 1, jogo.totalCutscenes);
        int titW = medirTexto(jogo.fonteJogo, tit, 28);
        desenharTexto(jogo.fonteJogo, tit, (LARGURA_JANELA - titW) / 2, cy + 20, 28, (Color){255, 182, 193, 255});

        if (jogo.indiceCutscene >= 0 && jogo.indiceCutscene < 7) {
            int imgW = 900;
            int imgH = 675;
            int imgX = cx + (boxW - imgW) / 2;
            int imgY = cy + 62;
            Texture2D tex = jogo.cutsceneSprites[jogo.indiceCutscene];
            if (tex.id > 0) {
                Rectangle origem = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
                Rectangle destino = { (float)imgX, (float)imgY, (float)imgW, (float)imgH };
                DrawTexturePro(tex, origem, destino, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
            }
            if (jogo.indiceCutscene == 3) {
                string nomeCarta = jogo.nomeJogador;
                size_t ini = nomeCarta.find_first_not_of(' ');
                size_t fim = nomeCarta.find_last_not_of(' ');
                if (ini == string::npos) {
                    nomeCarta = "Jogador";
                } else {
                    nomeCarta = nomeCarta.substr(ini, fim - ini + 1);
                }
                string saudacaoCarta = nomeCarta + ",";

                int larguraMaxCarta = 255;
                int tamNome = 34;
                while (tamNome > 10 && medirTexto(jogo.fonteJogo, saudacaoCarta.c_str(), tamNome) > larguraMaxCarta) {
                    tamNome--;
                }

                int nomeX = imgX + 310;
                int nomeY = imgY + 183 - tamNome / 2;
                desenharTexto(jogo.fonteJogo, saudacaoCarta.c_str(), nomeX, nomeY, tamNome, (Color){15, 15, 15, 255});
            }
            DrawRectangleLines(imgX, imgY, imgW, imgH, (Color){200, 160, 210, 255});
        } else if (jogo.indiceCutscene == 7) {
            int tam = 30;
            const char *l1 = "Você deve pegar todos os docinhos indicados por fase";
            const char *l2 = "para sobreviver e manter suas energias. O Guloso tem que";
            const char *l3 = "se alimentar constantemente dos docinhos pelo caminho.";
            const char *l4 = "Cuidado: se a fome zerar, ele perde uma de suas 3 vidas!";

            desenharTexto(jogo.fonteJogo, l1, centerX - medirTexto(jogo.fonteJogo, l1, tam) / 2, cy + 275, tam, WHITE);
            desenharTexto(jogo.fonteJogo, l2, centerX - medirTexto(jogo.fonteJogo, l2, tam) / 2, cy + 330, tam, WHITE);
            desenharTexto(jogo.fonteJogo, l3, centerX - medirTexto(jogo.fonteJogo, l3, tam) / 2, cy + 385, tam, WHITE);
            desenharTexto(jogo.fonteJogo, l4, centerX - medirTexto(jogo.fonteJogo, l4, tam) / 2, cy + 460, tam, (Color){255, 140, 140, 255});
        } else {
            int tam = 30;
            const char *l1 = "A chave para escapar de cada setor é o raro DOCE DOURADO.";
            const char *l2 = "Colete a cota necessária de doces para fazê-lo surgir,";
            const char *l3 = "pegue o Doce Dourado e corra para o portal da Saída (S)!";

            desenharTexto(jogo.fonteJogo, l1, centerX - medirTexto(jogo.fonteJogo, l1, tam) / 2, cy + 210, tam, WHITE);
            desenharTexto(jogo.fonteJogo, l2, centerX - medirTexto(jogo.fonteJogo, l2, tam) / 2, cy + 265, tam, WHITE);
            desenharTexto(jogo.fonteJogo, l3, centerX - medirTexto(jogo.fonteJogo, l3, tam) / 2, cy + 320, tam, WHITE);
            if (jogo.DoceDouradoSprite.id > 0) {
                int doceTam = 150;
                Rectangle origem = { 0.0f, 0.0f, (float)jogo.DoceDouradoSprite.width, (float)jogo.DoceDouradoSprite.height };
                Rectangle destino = { (float)(centerX - doceTam / 2), (float)(cy + 410), (float)doceTam, (float)doceTam };
                DrawTexturePro(jogo.DoceDouradoSprite, origem, destino, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
            }
        }

        desenharTexto(jogo.fonteJogo, "Clique com o mouse ou aperte qualquer tecla para continuar", cx + 70, cy + boxH - 48, 18, (Color){230, 210, 235, 255});

        DrawRectangle(bx, by, 90, 50, (Color){115, 185, 135, 255});
        DrawRectangleLines(bx, by, 90, 50, (Color){220, 245, 230, 255});
        int tAv = medirTexto(jogo.fonteJogo, "->", 26);
        desenharTexto(jogo.fonteJogo, "->", bx + (90 - tAv) / 2, by + 12, 26, WHITE);
        return;
    }

    if (jogo.estado == ESTADO_TUTORIAL) {
        desenharFundoJogo(jogo);
        int boxW = 1220;
        int boxH = 700;
        int cx = (LARGURA_JANELA - boxW) / 2;
        int cy = (ALTURA_JANELA - boxH) / 2;
        int bx = (LARGURA_JANELA - 280) / 2;
        int by = cy + boxH - 95;

        DrawRectangle(cx, cy, boxW, boxH, (Color){45, 35, 55, 255});
        DrawRectangleLines(cx, cy, boxW, boxH, (Color){255, 182, 193, 255});

        desenharTextoCentralizado(jogo.fonteJogo, "TUTORIAL E CONTROLES", cy + 40, 40, (Color){255, 182, 193, 255});
        desenharTexto(jogo.fonteJogo, "★ Teclas W, A, S, D ou SETAS: Movimentam o Guloso", cx + 65, cy + 125, 25, WHITE);
        desenharTexto(jogo.fonteJogo, "★ Fome e Energia: A barra diminui com o tempo!", cx + 65, cy + 187, 25, (Color){255, 200, 120, 255});
        desenharTexto(jogo.fonteJogo, "★ Doces Normais: Balas, Chocolates, Rosquinhas, Cupcakes e Bolos", cx + 65, cy + 249, 25, WHITE);
        desenharTexto(jogo.fonteJogo, "★ Piso de Caramelo: Deixa lento e drena a fome aos poucos", cx + 65, cy + 311, 25, (Color){255, 160, 90, 255});
        desenharTexto(jogo.fonteJogo, "★ Pirulito: Recupera 100% da fome (uso único)", cx + 65, cy + 373, 25, (Color){255, 140, 180, 255});
        desenharTexto(jogo.fonteJogo, "★ Inimigos e Sentinela: Tiram 1 VIDA direta se atingirem você", cx + 65, cy + 435, 25, (Color){255, 120, 120, 255});
        desenharTexto(jogo.fonteJogo, "★ Meta: Pegue o Doce Dourado e vá para a Saída (S)", cx + 65, cy + 497, 25, (Color){140, 235, 160, 255});

        DrawRectangle(bx, by, 280, 58, (Color){115, 185, 135, 255});
        DrawRectangleLines(bx, by, 280, 58, (Color){220, 245, 230, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "JOGAR AGORA", by + 16, 26, WHITE);
        return;
    }

    if (jogo.estado == ESTADO_REGRAS) {
       desenharFundoJogo(jogo);
        desenharTextoCentralizado(jogo.fonteJogo, "REGRAS DO JOGO", 45, 42, (Color){255, 182, 193, 255});

        int boxW = 1220;
        int boxH = 680;
        int cx = (LARGURA_JANELA - boxW) / 2;
        int cy = 120;
        int bx = (LARGURA_JANELA - 260) / 2;
        int by = cy + boxH + 45;

        DrawRectangle(cx, cy, boxW, boxH, (Color){40, 30, 45, 255});
        DrawRectangleLines(cx, cy, boxW, boxH, (Color){255, 182, 193, 255});

        BeginScissorMode(cx + 10, cy + 10, boxW - 20, boxH - 20);
        for (size_t i = 0; i < jogo.linhasRegras.size(); i++) {
            int y = cy + 25 + (int)i * 34 - (int)jogo.scrollRegras;
            if (y < cy - 40 || y > cy + boxH + 20) continue;

            const string &linha = jogo.linhasRegras[i];
            bool ehTitulo = (i == 0) || (!linha.empty() && linha[0] >= '1' && linha[0] <= '9');
            Color corLinha = ehTitulo ? (Color){255, 182, 193, 255} : WHITE;
            int tamLinha = ehTitulo ? 24 : 21;
            desenharTexto(jogo.fonteJogo, linha.c_str(), cx + 35, y, tamLinha, corLinha);
        }
        EndScissorMode();

        desenharTextoCentralizado(jogo.fonteJogo, "Use a rodinha do mouse ou setas CIMA/BAIXO para rolar", cy + boxH + 12, 18, (Color){210, 190, 220, 255});

        DrawRectangle(bx, by, 260, 54, (Color){110, 150, 200, 255});
        DrawRectangleLines(bx, by, 260, 54, (Color){220, 235, 250, 255});
        desenharTextoCentralizado(jogo.fonteJogo, "VOLTAR", by + 15, 24, WHITE);
        return;
    }

    if (jogo.estado == ESTADO_RANKING) {
        desenharFundoJogo(jogo);
        int titW = medirTexto(jogo.fonteJogo, "RANKING DE JOGADORES", 42);
        desenharTexto(jogo.fonteJogo, "RANKING DE JOGADORES", (LARGURA_JANELA - titW) / 2, 48, 42, (Color){255, 182, 193, 255});

        vector<Estatistica> ranking = obterRankingEstatisticas();
        int boxW = 1180;
        int boxH = 650;
        int cx = (LARGURA_JANELA - boxW) / 2;
        int cy = 120;
        int bx = (LARGURA_JANELA - 260) / 2;
        int by = cy + boxH + 45;

        DrawRectangle(cx, cy, boxW, boxH, (Color){40, 30, 45, 255});
        DrawRectangleLines(cx, cy, boxW, boxH, (Color){160, 120, 150, 255});

        desenharTexto(jogo.fonteJogo, "POS", cx + 40, cy + 26, 22, (Color){255, 182, 193, 255});
        desenharTexto(jogo.fonteJogo, "NOME", cx + 145, cy + 26, 22, (Color){255, 182, 193, 255});
        desenharTexto(jogo.fonteJogo, "PARTIDAS", cx + 490, cy + 26, 22, (Color){255, 182, 193, 255});
        desenharTexto(jogo.fonteJogo, "VITÓRIAS", cx + 670, cy + 26, 22, (Color){140, 235, 160, 255});
        desenharTexto(jogo.fonteJogo, "DERROTAS", cx + 850, cy + 26, 22, (Color){255, 130, 130, 255});
        desenharTexto(jogo.fonteJogo, "MAIOR PTS", cx + 1020, cy + 26, 22, (Color){255, 240, 180, 255});

        DrawLine(cx + 25, cy + 62, cx + boxW - 25, cy + 62, (Color){120, 90, 110, 255});

        int maxItens = min((int)ranking.size(), 10);
        for (int i = 0; i < maxItens; i++) {
            int y = cy + 84 + i * 52;
            desenharTexto(jogo.fonteJogo, TextFormat("%d.", i + 1), cx + 40, y, 22, WHITE);
            desenharTexto(jogo.fonteJogo, ranking[i].nome, cx + 145, y, 22, WHITE);
            desenharTexto(jogo.fonteJogo, TextFormat("%d", ranking[i].partidasJogadas), cx + 490, y, 22, WHITE);
            desenharTexto(jogo.fonteJogo, TextFormat("%d", ranking[i].vitorias), cx + 670, y, 22, (Color){140, 235, 160, 255});
            desenharTexto(jogo.fonteJogo, TextFormat("%d", ranking[i].derrotas), cx + 850, y, 22, (Color){255, 130, 130, 255});
            desenharTexto(jogo.fonteJogo, TextFormat("%d", ranking[i].maiorPontuacao), cx + 1020, y, 22, (Color){255, 240, 180, 255});
        }

        DrawRectangle(bx, by, 260, 54, (Color){110, 150, 200, 255});
        DrawRectangleLines(bx, by, 260, 54, (Color){220, 235, 250, 255});
        int tVoltar = medirTexto(jogo.fonteJogo, "VOLTAR", 24);
        desenharTexto(jogo.fonteJogo, "VOLTAR", bx + (260 - tVoltar) / 2, by + 15, 24, WHITE);
        return;
    }

    desenharCenario(jogo.faseAtual, jogo.portaAberta, jogo.boloSprite, jogo.sorveteInimigoSprite, jogo.paredesSprite, jogo.chaoSprite, jogo.carameloSprite, jogo.pisogeloSprite, jogo.portaASprite, jogo.portaFSprite, jogo.saidaSprite);
    desenharDoces(jogo.doces, jogo.balaSprite, jogo.chocolateSprite, jogo.donutSprite, jogo.jujubaSprite, jogo.pirulitoSprite, jogo.DoceDouradoSprite);
    desenharInimigos(jogo.inimigos, jogo.cupcakeInimigoSprite, jogo.rocamboleInimigoSprite);
    desenharProjeteis(jogo.projeteis, jogo.geloSprite);
    desenharGuloso(jogo.guloso, jogo.gulosoSprite);
    desenharPainel(jogo.guloso, jogo.numeroFase, jogo.tempoFase, jogo.faseAtual.metaDoces, jogo.coracaoSprite, jogo.frangoSprite, jogo.fontePainel);

    if (jogo.estado == ESTADO_PAUSA) {
        DrawRectangle(0, 0, LARGURA_JANELA, ALTURA_JANELA, (Color){15, 10, 20, 180});

        int cx = (LARGURA_JANELA - 380) / 2;
        int cy = (ALTURA_JANELA - 430) / 2;
        int sx = cx + 45;
        int bx = (LARGURA_JANELA - 220) / 2;

        DrawRectangle(cx, cy, 380, 430, (Color){45, 30, 45, 245});
        DrawRectangleLines(cx, cy, 380, 430, (Color){255, 182, 193, 255});
        int tw = medirTexto(jogo.fonteJogo, "JOGO PAUSADO", 26);
        desenharTexto(jogo.fonteJogo, "JOGO PAUSADO", (LARGURA_JANELA - tw) / 2, cy + 25, 26, (Color){255, 182, 193, 255});

        desenharTexto(jogo.fonteJogo, "Volume da Música:", sx, cy + 75, 18, WHITE);
        DrawRectangle(sx, cy + 105, 230, 20, (Color){70, 55, 80, 255});
        DrawRectangle(sx, cy + 105, (int)(230.0f * jogo.volumeMusicaFase), 20, (Color){170, 235, 190, 255});
        DrawRectangleLines(sx, cy + 105, 230, 20, WHITE);
        DrawCircle(sx + (int)(230.0f * jogo.volumeMusicaFase), cy + 115, 11, (Color){220, 255, 230, 255});
        desenharTexto(jogo.fonteJogo, TextFormat("%d%%", (int)(jogo.volumeMusicaFase * 100.0f + 0.5f)), sx + 245, cy + 105, 18, (Color){255, 240, 180, 255});

        DrawRectangle(bx, cy + 155, 220, 45, (Color){115, 185, 135, 255});
        DrawRectangleLines(bx, cy + 155, 220, 45, (Color){220, 245, 230, 255});
        int t1 = medirTexto(jogo.fonteJogo, "CONTINUAR", 18);
        desenharTexto(jogo.fonteJogo, "CONTINUAR", bx + (220 - t1) / 2, cy + 168, 18, WHITE);

        DrawRectangle(bx, cy + 215, 220, 45, (Color){110, 150, 200, 255});
        DrawRectangleLines(bx, cy + 215, 220, 45, (Color){220, 235, 250, 255});
        int t2 = medirTexto(jogo.fonteJogo, "REINICIAR FASE", 18);
        desenharTexto(jogo.fonteJogo, "REINICIAR FASE", bx + (220 - t2) / 2, cy + 228, 18, WHITE);

        DrawRectangle(bx, cy + 275, 220, 45, (Color){215, 160, 100, 255});
        DrawRectangleLines(bx, cy + 275, 220, 45, (Color){255, 240, 220, 255});
        int t3 = medirTexto(jogo.fonteJogo, "VOLTAR AO MENU", 18);
        desenharTexto(jogo.fonteJogo, "VOLTAR AO MENU", bx + (220 - t3) / 2, cy + 288, 18, WHITE);

        DrawRectangle(bx, cy + 335, 220, 45, (Color){215, 110, 110, 255});
        DrawRectangleLines(bx, cy + 335, 220, 45, (Color){255, 225, 225, 255});
        int t4 = medirTexto(jogo.fonteJogo, "SAIR DO JOGO", 18);
        desenharTexto(jogo.fonteJogo, "SAIR DO JOGO", bx + (220 - t4) / 2, cy + 348, 18, WHITE);
    }

    if (jogo.estado == ESTADO_VITORIA) {
        desenharMensagem("PARABÉNS", "Você comeu todos os doces e evitou o caos!", (Color){60, 240, 90, 255}, jogo.fonteJogo);
        int boardW = COLUNAS * TAM_CELULA;
        int b1X = (boardW - 310) / 2;
        int b2X = b1X + 170;
        int by = (ALTURA_JANELA - 180) / 2 + 115;

        DrawRectangle(b1X, by, 140, 45, (Color){50, 160, 70, 255});
        DrawRectangleLines(b1X, by, 140, 45, WHITE);
        int tRei = medirTexto(jogo.fonteJogo, "REINICIAR", 17);
        desenharTexto(jogo.fonteJogo, "REINICIAR", b1X + (140 - tRei) / 2, by + 13, 17, WHITE);

        DrawRectangle(b2X, by, 140, 45, (Color){60, 100, 180, 255});
        DrawRectangleLines(b2X, by, 140, 45, WHITE);
        int tRnk = medirTexto(jogo.fonteJogo, "RANKING", 17);
        desenharTexto(jogo.fonteJogo, "RANKING", b2X + (140 - tRnk) / 2, by + 13, 17, WHITE);
    } else if (jogo.estado == ESTADO_GAME_OVER) {
        desenharMensagem("GAME OVER!", "Suas vidas acabaram!", (Color){255, 60, 60, 255}, jogo.fonteJogo);
        int boardW = COLUNAS * TAM_CELULA;
        int b1X = (boardW - 310) / 2;
        int b2X = b1X + 170;
        int by = (ALTURA_JANELA - 180) / 2 + 115;

        DrawRectangle(b1X, by, 140, 45, (Color){50, 160, 70, 255});
        DrawRectangleLines(b1X, by, 140, 45, WHITE);
        int tRei = medirTexto(jogo.fonteJogo, "REINICIAR", 17);
        desenharTexto(jogo.fonteJogo, "REINICIAR", b1X + (140 - tRei) / 2, by + 13, 17, WHITE);

        DrawRectangle(b2X, by, 140, 45, (Color){180, 50, 50, 255});
        DrawRectangleLines(b2X, by, 140, 45, WHITE);
        int tRnk = medirTexto(jogo.fonteJogo, "MENU", 17);
        desenharTexto(jogo.fonteJogo, "MENU", b2X + (140 - tRnk) / 2, by + 13, 17, WHITE);
    }
}