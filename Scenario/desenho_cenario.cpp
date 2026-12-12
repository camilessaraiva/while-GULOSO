#include "desenho_cenario.h"
#include <cstdio>
#include <cmath>

using namespace std;

static void desenharSpriteCelula(Texture2D textura, float x, float y) {
    Rectangle origem = {
        0.0f, 0.0f,
        (float)textura.width,
        (float)textura.height
    };
    Rectangle destino = {
        x, y,
        (float)TAM_CELULA, (float)TAM_CELULA
    };
    Vector2 pivo = { 0.0f, 0.0f };
    DrawTexturePro(textura, origem, destino, pivo, 0.0f, WHITE);
}

void desenharCenario(const Fase &fase, bool portaAberta, Texture2D boloSprite, Texture2D sorveteInimigoSprite, Texture2D paredesSprite, Texture2D chaoSprite, Texture2D carameloSprite, Texture2D pisogeloSprite, Texture2D portaASprite, Texture2D portaFSprite, Texture2D saidaSprite) {
    ClearBackground((Color){245, 240, 235, 255});

    for (int l = 0; l < LINHAS; l++) {
        for (int c = 0; c < COLUNAS; c++) {
            int x = c * TAM_CELULA;
            int y = l * TAM_CELULA;
            int cel = fase.mapa[l][c];

            desenharSpriteCelula(chaoSprite, (float)x, (float)y);

            if (cel == PAREDE_FIXA) {
                desenharSpriteCelula(paredesSprite, (float)x, (float)y);
            } else if (cel == CAMPO_ELETRICO) {
                desenharSpriteCelula(carameloSprite, (float)x, (float)y);
            } else if (cel == ESTACAO_ENERGIA) {
                desenharSpriteCelula(boloSprite, (float)x, (float)y);
            } else if (cel == SAIDA) {
                desenharSpriteCelula(saidaSprite, (float)x, (float)y);
            } else if (cel == OBS_BASICO) {
                desenharSpriteCelula(pisogeloSprite, (float)x, (float)y);
            } else if (cel == OBS_INTER) {
                desenharSpriteCelula(portaAberta ? portaASprite : portaFSprite, (float)x, (float)y);
            } else if (cel == OBS_ESPECIAL) {
                desenharSpriteCelula(sorveteInimigoSprite, (float)x, (float)y);
            } else if (cel == PERIGO) {
                DrawRectangle(x, y, TAM_CELULA, TAM_CELULA, (Color){240, 100, 100, 180});
            }
        }
    }
}

void desenharGuloso(const Guloso &guloso, Texture2D textura) {
    if (guloso.tempoInvulneravel > 0.0f) {
        if ((int)(guloso.tempoInvulneravel * 10) % 2 == 0) return; //pisca qd invulneravel
    }
    float x = (float)(guloso.coluna * TAM_CELULA);
    float y = (float)(guloso.linha * TAM_CELULA);


    Rectangle origem = { 
        0.0f, 0.0f, 
        (float)textura.width, 
        (float)textura.height 
    };

    Rectangle destino = { 
        x, y, 
        (float)TAM_CELULA, (float)TAM_CELULA 
    };

    Vector2 pivo = { 0.0f, 0.0f };

    DrawTexturePro(textura, origem, destino, pivo, 0.0f, WHITE);
}

void desenharInimigos(const vector<Inimigo> &inimigos, Texture2D cupcakeInimigoSprite, Texture2D rocamboleInimigoSprite) {
    for (const auto &ini : inimigos) {
        if (ini.tipo == PATRULHEIRO) {
            float x = (float)(ini.coluna * TAM_CELULA);
            float y = (float)(ini.linha * TAM_CELULA);
            Rectangle origem = { 
                0.0f, 0.0f, 
                (float)cupcakeInimigoSprite.width, 
                (float)cupcakeInimigoSprite.height 
            };
            Rectangle destino = { 
                x, y, 
                (float)TAM_CELULA, (float)TAM_CELULA 
            };
            Vector2 pivo = { 0.0f, 0.0f };
            DrawTexturePro(cupcakeInimigoSprite, origem, destino, pivo, 0.0f, WHITE);
        } else if (ini.tipo == PERSEGUIDOR) {
            float x = (float)(ini.coluna * TAM_CELULA);
            float y = (float)(ini.linha * TAM_CELULA);
            Rectangle origem = { 
                0.0f, 0.0f, 
                (float)rocamboleInimigoSprite.width, 
                (float)rocamboleInimigoSprite.height 
            };
            Rectangle destino = { 
                x, y, 
                (float)TAM_CELULA, (float)TAM_CELULA 
            };
            Vector2 pivo = { 0.0f, 0.0f };
            DrawTexturePro(rocamboleInimigoSprite, origem, destino, pivo, 0.0f, WHITE);
        }
    }
}

void desenharProjeteis(const vector<Projetil> &projeteis, Texture2D geloSprite) {
    for (const auto &p : projeteis) {
        if (!p.ativo) continue;
        Rectangle origem = { 
            0.0f, 0.0f, 
            (float)geloSprite.width, 
            (float)geloSprite.height 
        };
        Rectangle destino = { 
            p.x, p.y, 
            (float)TAM_CELULA, (float)TAM_CELULA 
        };
        Vector2 pivo = { (float)TAM_CELULA / 2.0f, (float)TAM_CELULA / 2.0f };
        DrawTexturePro(geloSprite, origem, destino, pivo, 0.0f, WHITE);
    }
}

void desenharDoces(const vector<DoceItem> &doces, Texture2D doceBala, Texture2D doceChocolate, Texture2D doceRosquinha, Texture2D doceJujuba, Texture2D docePirulito, Texture2D doceDourado) {
    for (const auto &d : doces) {
        if (!d.ativo) continue;

        Texture2D textura;
        switch (d.tipo) {
            case DOCE_BALA:
                textura = doceBala;
                break;
            case DOCE_CHOCOLATE:
                textura = doceChocolate;
                break;
            case DOCE_ROSQUINHA:
                textura = doceRosquinha;
                break;
            case DOCE_JUJUBA:
                textura = doceJujuba;
                break;
            case DOCE_PIRULITO:
                textura = docePirulito;
                break;
            case DOCE_DOURADO:
                textura = doceDourado;
                break;
            default:
                continue;
        }

        float x = (float)(d.coluna * TAM_CELULA);
        float y = (float)(d.linha * TAM_CELULA);

        Rectangle origem = { 
            0.0f, 0.0f, 
            (float)textura.width, 
            (float)textura.height 
        };

        Rectangle destino = { 
            x, y, 
            (float)TAM_CELULA, (float)TAM_CELULA 
        };

        Vector2 pivo = { 0.0f, 0.0f };

        DrawTexturePro(textura, origem, destino, pivo, 0.0f, WHITE);
    }
}

void desenharPainel(const Guloso &guloso, int numeroFase, float tempoRestante, int metaDoces, Texture2D coracaoSprite, Texture2D frangoSprite, Font fonte) {
    int px = COLUNAS * TAM_CELULA;
    DrawRectangle(px, 0, PAINEL_LARGURA, ALTURA_JANELA, (Color){45, 30, 40, 255});
    DrawLine(px, 0, px, ALTURA_JANELA, (Color){85, 60, 75, 255});

    desenharTexto(fonte, "WHILE (GULOSO)", px + 40, 25, 24, (Color){255, 182, 193, 255});
    desenharTexto(fonte, TextFormat("FASE %d DE %d", numeroFase, NUM_FASES), px + 80, 58, 16, (Color){230, 210, 220, 255});

    desenharTexto(fonte, "VIDAS:", px + 25, 95, 15, WHITE);
    Rectangle origemCoracao = { 0.0f, 0.0f, (float)coracaoSprite.width, (float)coracaoSprite.height };
    for (int i = 0; i < VIDAS_INICIAIS; i++) {
        float hx = (float)(px + 100 + i * 26);
        float hy = 102.0f;
        float tamCoracao = 30.0f;
        Rectangle destinoCoracao = { hx - tamCoracao / 2.0f, hy - tamCoracao / 2.0f, tamCoracao, tamCoracao };
        Color corCoracao = (i < guloso.vidas) ? WHITE : (Color){80, 65, 75, 140};
        DrawTexturePro(coracaoSprite, origemCoracao, destinoCoracao, (Vector2){0.0f, 0.0f}, 0.0f, corCoracao);
    }

    desenharTexto(fonte, "FOME / SACIEDADE:", px + 25, 130, 15, WHITE);

    float pct = guloso.energia / (float)ENERGIA_MAXIMA;
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 1.0f) pct = 1.0f;

    float fx = (float)(px + 72);
    float fy = 162.0f;
    float tamFrango = 84.0f;
    Rectangle origemFrango = { 0.0f, 0.0f, (float)frangoSprite.width, (float)frangoSprite.height };
    Rectangle destinoFrango = { fx - tamFrango / 2.0f, fy - tamFrango / 2.0f, tamFrango, tamFrango };
    Color corFrango = (pct <= 0.05f) ? (Color){110, 100, 105, 170} : ((pct <= 0.30f) ? (Color){255, 195, 175, 255} : WHITE);
    DrawTexturePro(frangoSprite, origemFrango, destinoFrango, (Vector2){0.0f, 0.0f}, 0.0f, corFrango);

    DrawRectangle(px + 130, 152, 135, 16, (Color){25, 15, 20, 255});
    DrawRectangleLines(px + 130, 152, 135, 16, (Color){140, 110, 125, 255});
    Color corBarraAux = (pct > 0.5f) ? (Color){210, 130, 50, 255} : ((pct > 0.25f) ? (Color){230, 170, 40, 255} : RED);
    DrawRectangle(px + 132, 154, (int)(131 * pct), 12, corBarraAux);
    desenharTexto(fonte, TextFormat("%d%%", (int)(pct * 100)), px + 175, 153, 13, WHITE);

    int min = (int)tempoRestante / 60;
    int seg = (int)tempoRestante % 60;
    desenharTexto(fonte, "TEMPO RESTANTE:", px + 25, 190, 15, WHITE);
    Color corTempo = (tempoRestante < 60.0f) ? RED : (Color){180, 240, 255, 255};
    desenharTexto(fonte, TextFormat("%02d:%02d", min, seg), px + 180, 190, 18, corTempo);

    DrawLine(px + 25, 225, px + 265, 225, (Color){90, 70, 85, 255});

    desenharTexto(fonte, "INVENTARIO & DOCES", px + 45, 240, 17, (Color){255, 200, 100, 255});
    desenharTexto(fonte, TextFormat("Doces: %d / %d", guloso.docesColetados, metaDoces), px + 25, 275, 16, WHITE);
    desenharTexto(fonte, TextFormat("Pontuacao: %d pts", guloso.pontos), px + 25, 305, 16, (Color){255, 230, 120, 255});

    desenharTexto(fonte, "Doce Dourado:", px + 25, 345, 15, WHITE);
    int dx = px + 180;
    int dy = 352;
    if (guloso.temDoceDourado) {
        DrawCircle(dx, dy, 12, (Color){255, 215, 0, 255});
        DrawCircleLines(dx, dy, 12, WHITE);
        DrawCircle(dx, dy, 6, (Color){255, 245, 140, 255});
        desenharTexto(fonte, "OBTIDO!", px + 205, 345, 14, (Color){100, 255, 120, 255});
    } else {
        DrawCircle(dx, dy, 12, (Color){90, 80, 85, 140});
        DrawCircleLines(dx, dy, 12, (Color){120, 110, 115, 140});
        DrawCircle(dx, dy, 6, (Color){100, 95, 100, 140});
        desenharTexto(fonte, "PENDENTE", px + 200, 345, 13, (Color){160, 145, 150, 180});
    }

    DrawLine(px + 25, 395, px + 265, 395, (Color){90, 70, 85, 255});

    desenharTexto(fonte, "CONTROLES:", px + 25, 415, 15, (Color){200, 190, 200, 255});
    desenharTexto(fonte, "• Mover: Setas ou W A S D", px + 25, 440, 13, (Color){180, 175, 180, 255});
    desenharTexto(fonte, "• R: Ver regras da fase", px + 25, 465, 13, (Color){180, 175, 180, 255});
    desenharTexto(fonte, "• ESC: Menu principal", px + 25, 490, 13, (Color){180, 175, 180, 255});
}

void desenharMensagem(const char *titulo, const char *subtitulo, Color cor, Font fonte) {
    int larg = 500;
    int alt = 180;
    int x = (COLUNAS * TAM_CELULA - larg) / 2;
    int y = (ALTURA_JANELA - alt) / 2;
    DrawRectangle(x, y, larg, alt, (Color){25, 20, 30, 235});
    DrawRectangleLines(x, y, larg, alt, cor);
    int tLargura = medirTexto(fonte, titulo, 28);
    desenharTexto(fonte, titulo, x + (larg - tLargura) / 2, y + 35, 28, cor);
    int sLargura = medirTexto(fonte, subtitulo, 16);
    desenharTexto(fonte, subtitulo, x + (larg - sLargura) / 2, y + 95, 16, WHITE);
}

int lerDirecaoTeclado() {
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) return CIMA;
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) return BAIXO;
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) return ESQUERDA;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) return DIREITA;
    return -1;
}

// Função para desenhar texto com uma fonte específica
const float ESPACAMENTO_FONTE = 1.5f;

void desenharTexto(Font fonte, const char *texto, int x, int y, int tamanho, Color cor) {
    DrawTextEx(fonte, texto, (Vector2){(float)x, (float)y}, (float)tamanho, ESPACAMENTO_FONTE, cor);

}
int medirTexto(Font fonte, const char *texto, int tamanho) {

    Vector2 medida = MeasureTextEx(fonte, texto, (float)tamanho, ESPACAMENTO_FONTE);
    return (int)medida.x;
}