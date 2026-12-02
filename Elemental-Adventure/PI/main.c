// Elemental Adventure (Allegro 5)
//
// Controles: setas = andar | E = espada | Q = picareta | R = escudo | T = raio
//            F = fornalha (na casa) | 1 a 4 = responder (boss) | F11 = tela cheia | ESC = sair
// As pastas Assets/ e assets_cave/ precisam estar na pasta do projeto.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>

#define LARGURA 1280
#define ALTURA 720

#define VIDA_MAX 5
#define NUM_SLIMES 4
#define NUM_ESQ 3
#define NUM_MORCEGOS 3
#define NUM_GOLEMS 2
#define NUM_VEIOS 6
#define NUM_FLECHAS 10
#define NUM_ELEMENTOS 5
#define NUM_NIVEIS 5
#define NIVEL_BOSS (NUM_NIVEIS - 1)
#define NUM_FERR 3
#define MISSAO_META 3
#define NUM_PERGUNTAS 21
#define NUM_PROJ_BOSS 8
#define NUM_CURIOSIDADES 10

#define SLIME_VIDA 2
#define ESQ_VIDA 3
#define MORCEGO_VIDA 2
#define GOLEM_VIDA 12
#define DANO_ESPADA 1
#define DANO_ESPADA_REF 2
#define BONUS_ALCANCE 30
#define ALCANCE_GOLPE 60
#define MORCEGO_VEL 2.6f
#define GOLEM_VEL 0.7f
#define ESQ_VEL 0.9f
#define FLECHA_VEL 5.0f
#define RAIO_PERSEGUIR 260.0f
#define RAIO_MORCEGO 520.0f
#define RAIO_GOLEM 420.0f
#define CUSTO_RECEITA 3
#define CUSTO_RAIO_ZN 3
#define CUSTO_RAIO_CU 1

#define ESCUDO_DURACAO 30
#define ESCUDO_RECARGA 90
#define DANO_REFLEXO 2

#define RAIO_DANO 2
#define RAIO_RECARGA 120
#define RAIO_LARGURA 24
#define RAIO_VISIVEL 12

#define BOSS_VIDA 8
#define BOSS_VEL 1.2f
#define BOSS_PRIMEIRA 180
#define BOSS_INTERVALO 420
#define BOSS_TEMPO_TIRO 70
#define BOSS_PROJ_VEL 4.0f
#define BOSS_W 100
#define BOSS_H 130

#define CAV_X_MIN 45
#define CAV_X_MAX 1235
#define CAV_Y_MIN 215
#define CAV_Y_MAX 625

#define TAM_VEIO 64
#define SLIME_W 32
#define SLIME_H 28
#define ESQ_W 36
#define ESQ_H 50
#define MORCEGO_W 30
#define MORCEGO_H 22
#define GOLEM_W 56
#define GOLEM_H 64

#define MAX_OBST 40
#define MAX_OBJ 40

#define FORN_X 870
#define FORN_Y 60
#define FORN_W 190
#define FORN_H 200

#define TILE 48
#define CAMINHO_Y 384
#define LAGO_X 672
#define LAGO_Y 96
#define LAGO_COLS 6
#define LAGO_LINHAS 4
#define POSTE_ESQ_X 350
#define POSTE_DIR_X 880
#define POSTE_Y (CAMINHO_Y - 90)
#define BAU_X 520
#define BAU_Y 300

#define CAV_PASTA "assets_cave/Objects_separately/"
#define CAV_NUM_IMGS 8
#define CAV_ROCHA_G 0
#define CAV_ROCHA_M 1
#define CAV_ROCHA_P 2
#define CAV_CRISTAL_M 3
#define CAV_CRISTAL_P 4
#define CAV_COGUMELO 5
#define CAV_FOGUEIRA 6
#define CAV_ESQUELETO 7

#define FERRO 0
#define COBRE 1
#define ZINCO 2
#define PRATA 3
#define OURO 4

#define FERR_ESCUDO 0
#define FERR_ESPADA 1
#define FERR_RAIO 2

typedef struct {
    const char* simbolo;
    const char* nome;
    int numero;
    const char* uso;
    int r, g, b;
} Elemento;

Elemento elementos[NUM_ELEMENTOS] = {
    { "Fe", "Ferro",  26, "usado para fazer aco",            184, 90, 42 },
    { "Cu", "Cobre",  29, "usado em fios eletricos",         40, 160, 140 },
    { "Zn", "Zinco",  30, "protege o ferro da ferrugem",     110, 140, 180 },
    { "Ag", "Prata",  47, "melhor condutor de eletricidade", 200, 205, 220 },
    { "Au", "Ouro",   79, "nao enferruja e vira joia",       214, 160, 32 }
};

int alvo_nivel[NUM_NIVEIS] = { FERRO, COBRE, ZINCO, OURO, OURO };
int distratores[NUM_NIVEIS][2] = { { COBRE, ZINCO },{ FERRO, PRATA },{ COBRE, PRATA },{ PRATA, COBRE },{ PRATA, COBRE } };

int tipo_pista[NUM_NIVEIS] = { 0, 1, 1, 2, 0 };

typedef struct {
    const char* nome;
    const char* efeito;
    int elemento;
    int custo;
    int elemento2;
    int custo2;
} Receita;

Receita receitas[NUM_FERR] = {
    { "Escudo",                "tecla R: levanta e reflete as flechas",     FERRO, CUSTO_RECEITA, -1, 0 },
    { "Espada reforcada",      "mais alcance e 2 de dano por golpe",        COBRE, CUSTO_RECEITA, -1, 0 },
    { "Raio de zinco e cobre", "tecla T: raio que atravessa e da 2 de dano", ZINCO, CUSTO_RAIO_ZN, COBRE, CUSTO_RAIO_CU }
};

typedef struct {
    const char* enunciado;
    const char* alt[4];
    int correta;
} Pergunta;

Pergunta perguntas[NUM_PERGUNTAS] = {
    { "QUAL E O SIMBOLO DO FERRO?",{ "Fe", "Fr", "Fo", "Ir" }, 0 },
    { "QUAL E O SIMBOLO DO COBRE?",{ "Co", "Cb", "Cu", "Cr" }, 2 },
    { "QUAL E O SIMBOLO DO ZINCO?",{ "Zi", "Zn", "Zc", "Sn" }, 1 },
    { "QUAL E O SIMBOLO DA PRATA?",{ "Pt", "Pr", "Ag", "Au" }, 2 },
    { "QUAL E O SIMBOLO DO OURO?",{ "Au", "Ag", "Or", "Ou" }, 0 },
    { "QUAL O NUMERO ATOMICO DO FERRO?",{ "24", "26", "29", "30" }, 1 },
    { "QUAL O NUMERO ATOMICO DO COBRE?",{ "29", "30", "47", "26" }, 0 },
    { "QUAL O NUMERO ATOMICO DO ZINCO?",{ "26", "29", "30", "79" }, 2 },
    { "QUAL O NUMERO ATOMICO DO OURO?",{ "47", "79", "29", "80" }, 1 },
    { "QUAL O NUMERO ATOMICO DA PRATA?",{ "47", "79", "46", "30" }, 0 },
    { "QUAL ELEMENTO E USADO PARA FAZER ACO?",{ "Ouro", "Prata", "Ferro", "Zinco" }, 2 },
    { "QUAL ELEMENTO E MUITO USADO EM FIOS ELETRICOS?",{ "Cobre", "Ferro", "Ouro", "Zinco" }, 0 },
    { "QUAL ELEMENTO PROTEGE O FERRO DA FERRUGEM?",{ "Prata", "Zinco", "Ouro", "Cobre" }, 1 },
    { "QUAL METAL E O MELHOR CONDUTOR DE ELETRICIDADE?",{ "Ouro", "Cobre", "Ferro", "Prata" }, 3 },
    { "QUAL ELEMENTO NAO ENFERRUJA E VIRA JOIA?",{ "Ouro", "Ferro", "Zinco", "Cobre" }, 0 },
    { "O ELEMENTO DE SIMBOLO Ag SE CHAMA:",{ "Argonio", "Prata", "Aluminio", "Ouro" }, 1 },
    { "A PILHA DE DANIELL USA ZINCO E QUAL OUTRO METAL?",{ "Ouro", "Ferro", "Cobre", "Prata" }, 2 },
    { "O SIMBOLO Fe VEM DO NOME LATINO:",{ "Ferrus", "Ferrum", "Feron", "Ferrio" }, 1 },
    { "O SIMBOLO Au VEM DO NOME LATINO:",{ "Aurum", "Argentum", "Auris", "Aureo" }, 0 },
    { "QUAL METAL MISTURADO COM COBRE FORMA O LATAO?",{ "Ferro", "Zinco", "Ouro", "Prata" }, 1 },
    { "QUAL DESTES METAIS E ATRAIDO POR UM IMA?",{ "Ouro", "Prata", "Cobre", "Ferro" }, 3 }
};

typedef struct {
    const char* simbolo;
    const char* texto;
} Curiosidade;

Curiosidade curiosidades[NUM_CURIOSIDADES] = {
    { "Fe", "O FERRO ENFERRUJA AO REAGIR COM O OXIGENIO E A AGUA" },
    { "Cu", "A ESTATUA DA LIBERDADE E DE COBRE E FICOU VERDE COM O TEMPO" },
    { "Zn", "O ZINCO PROTEGE O FERRO DA FERRUGEM: ISSO SE CHAMA GALVANIZACAO" },
    { "Ag", "A PRATA ESCURECE PORQUE REAGE COM O ENXOFRE DO AR" },
    { "Au", "O OURO NAO ENFERRUJA E PODE VIRAR FOLHAS FINISSIMAS" },
    { "Hg", "O MERCURIO E O UNICO METAL LIQUIDO EM TEMPERATURA AMBIENTE" },
    { "H",  "O HIDROGENIO E O ELEMENTO MAIS ABUNDANTE DO UNIVERSO" },
    { "C",  "O DIAMANTE E O GRAFITE SAO FEITOS SO DE CARBONO" },
    { "O",  "O OXIGENIO E O GAS QUE USAMOS PARA RESPIRAR" },
    { "Na", "O SODIO REAGE COM A AGUA E POR ISSO E GUARDADO LONGE DELA" }
};

typedef struct {
    float x, y, w, h;
} Retangulo;

typedef struct {
    float x, y;
    int w, h;
    int vel;
    int vida;
    int dir;
    int invulneravel;
    int tempo_ataque;
    int ferramenta;
    int coluna, linha;
    int contador_anim;
} Jogador;

typedef struct {
    float x, y;
    int vida;
    int dir;
    float vel;
    float lim_esq, lim_dir;
    int frame, contador;
    int dano;
} Slime;

typedef struct {
    float x, y;
    int vida;
    int dir;
    int andando;
    int frame, contador;
    int recarga;
    int tempo_tiro;
    int dano;
} Esqueleto;

typedef struct {
    float x, y;
    int vida;
    int dir;
    float vel;
    float onda;
    int recuo;
    int frame, contador;
    int dano;
} Morcego;

typedef struct {
    float x, y;
    int vida;
    int andando;
    int frame, contador;
    int dano;
} Golem;

typedef struct {
    float x, y, vx, vy;
    int ativa;
    int refletida;
} Flecha;

typedef struct {
    float x, y;
    int vida;
    int ativo;
    int elemento;
} Minerio;

typedef struct {
    ALLEGRO_BITMAP* img;
    float sx, sy, sw, sh;
    float dx, dy, esc;
    float base_y;
} Objeto;

ALLEGRO_BITMAP* tela;
ALLEGRO_BITMAP* img_player;
ALLEGRO_BITMAP* img_player_acoes;
ALLEGRO_BITMAP* img_slime;
ALLEGRO_BITMAP* img_esq;
ALLEGRO_BITMAP* img_grama;
ALLEGRO_BITMAP* img_caminho;
ALLEGRO_BITMAP* img_agua;
ALLEGRO_BITMAP* img_decor;
ALLEGRO_BITMAP* img_casa;
ALLEGRO_BITMAP* img_arvore;
ALLEGRO_BITMAP* img_arvore_peq;
ALLEGRO_BITMAP* img_bau;
ALLEGRO_BITMAP* img_int_piso;
ALLEGRO_BITMAP* img_int_parede_topo;
ALLEGRO_BITMAP* img_int_parede_base;
ALLEGRO_BITMAP* img_int_capacho;
ALLEGRO_BITMAP* img_int_cama;
ALLEGRO_BITMAP* img_int_mesa;
ALLEGRO_BITMAP* img_int_escrivaninha;
ALLEGRO_BITMAP* img_int_tapete;
ALLEGRO_BITMAP* img_int_fornalha;
ALLEGRO_BITMAP* img_int_estante;
ALLEGRO_BITMAP* img_int_janela;
ALLEGRO_BITMAP* img_int_bau;
ALLEGRO_BITMAP* img_cav[CAV_NUM_IMGS];

Slime slimes[NUM_SLIMES];
Esqueleto esqueletos[NUM_ESQ];
Morcego morcegos[NUM_MORCEGOS];
Golem golens[NUM_GOLEMS];
Minerio minerios[NUM_VEIOS];
Flecha flechas[NUM_FLECHAS];
Flecha proj_boss[NUM_PROJ_BOSS];

int nivel = 0;
int nivel_max = 0;
int progresso[NUM_NIVEIS];
int erros[NUM_NIVEIS];
int coletados[NUM_ELEMENTOS];

int fabricada[NUM_FERR];
int menu_craft = 0;
char msg_craft[80];

int escudo_ativo = 0;
int escudo_recarga = 0;
int escudo_brilho = 0;
int raio_recarga = 0;
int raio_tempo = 0;
float raio_ax = 0, raio_ay = 0, raio_bx = 0, raio_by = 0;

int boss_vida = 0;
float boss_x = 560, boss_y = 235;
int boss_dir = 1;
int boss_dano = 0;
int boss_anim = 0;
int boss_tempo_tiro = 0;
int boss_tempo_pergunta = 0;
int pergunta_aberta = 0;
int pergunta_atual = 0;
int perguntas_usadas[NUM_PERGUNTAS];
int n_usadas = 0;

int fim_jogo = 0;
int morto = 0;
int opcao_menu = 0;
int morte_idx = 0;

char aviso[2][80];
int aviso_t = 0;
int aviso_tipo = 0;

const char* caracteres = " -():/!0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ?+.,";

const unsigned char letras[47][7] = {
    { 0,0,0,0,0,0,0 },                          // espaco
    { 0,0,0,0x1F,0,0,0 },                       // -
    { 0x02,0x04,0x08,0x08,0x08,0x04,0x02 },     // (
    { 0x08,0x04,0x02,0x02,0x02,0x04,0x08 },     // )
    { 0,0x0C,0x0C,0,0x0C,0x0C,0 },              // :
    { 0x01,0x01,0x02,0x04,0x08,0x10,0x10 },     // /
    { 0x04,0x04,0x04,0x04,0x04,0,0x04 },        // !
    { 0x0E,0x11,0x13,0x15,0x19,0x11,0x0E },     // 0
    { 0x04,0x0C,0x04,0x04,0x04,0x04,0x0E },     // 1
    { 0x0E,0x11,0x01,0x02,0x04,0x08,0x1F },     // 2
    { 0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E },     // 3
    { 0x02,0x06,0x0A,0x12,0x1F,0x02,0x02 },     // 4
    { 0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E },     // 5
    { 0x06,0x08,0x10,0x1E,0x11,0x11,0x0E },     // 6
    { 0x1F,0x01,0x02,0x04,0x08,0x08,0x08 },     // 7
    { 0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E },     // 8
    { 0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C },     // 9
    { 0x0E,0x11,0x11,0x1F,0x11,0x11,0x11 },     // A
    { 0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E },     // B
    { 0x0E,0x11,0x10,0x10,0x10,0x11,0x0E },     // C
    { 0x1E,0x11,0x11,0x11,0x11,0x11,0x1E },     // D
    { 0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F },     // E
    { 0x1F,0x10,0x10,0x1E,0x10,0x10,0x10 },     // F
    { 0x0E,0x11,0x10,0x17,0x11,0x11,0x0F },     // G
    { 0x11,0x11,0x11,0x1F,0x11,0x11,0x11 },     // H
    { 0x0E,0x04,0x04,0x04,0x04,0x04,0x0E },     // I
    { 0x07,0x02,0x02,0x02,0x02,0x12,0x0C },     // J
    { 0x11,0x12,0x14,0x18,0x14,0x12,0x11 },     // K
    { 0x10,0x10,0x10,0x10,0x10,0x10,0x1F },     // L
    { 0x11,0x1B,0x15,0x15,0x11,0x11,0x11 },     // M
    { 0x11,0x19,0x15,0x13,0x11,0x11,0x11 },     // N
    { 0x0E,0x11,0x11,0x11,0x11,0x11,0x0E },     // O
    { 0x1E,0x11,0x11,0x1E,0x10,0x10,0x10 },     // P
    { 0x0E,0x11,0x11,0x11,0x15,0x12,0x0D },     // Q
    { 0x1E,0x11,0x11,0x1E,0x14,0x12,0x11 },     // R
    { 0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E },     // S
    { 0x1F,0x04,0x04,0x04,0x04,0x04,0x04 },     // T
    { 0x11,0x11,0x11,0x11,0x11,0x11,0x0E },     // U
    { 0x11,0x11,0x11,0x11,0x11,0x0A,0x04 },     // V
    { 0x11,0x11,0x11,0x15,0x15,0x1B,0x11 },     // W
    { 0x11,0x11,0x0A,0x04,0x0A,0x11,0x11 },     // X
    { 0x11,0x11,0x0A,0x04,0x04,0x04,0x04 },     // Y
    { 0x1F,0x01,0x02,0x04,0x08,0x10,0x1F },     // Z
    { 0x0E,0x11,0x01,0x02,0x04,0,0x04 },        // ?
    { 0,0x04,0x04,0x1F,0x04,0x04,0 },           // +
    { 0,0,0,0,0,0x0C,0x0C },                    // .
    { 0,0,0,0,0x0C,0x04,0x08 }                  // ,
};

void desenhar_texto(const char* texto, float x, float y, int esc, ALLEGRO_COLOR cor, int centro) {
    int i, linha, coluna;
    int tamanho = (int)strlen(texto);

    if (centro) {
        x = x - (tamanho * 6 * esc) / 2.0f;
    }

    for (i = 0; i < tamanho; i++) {
        char c = toupper((unsigned char)texto[i]);
        const char* pos = strchr(caracteres, c);

        if (pos != NULL) {
            int indice = pos - caracteres;
            for (linha = 0; linha < 7; linha++) {
                for (coluna = 0; coluna < 5; coluna++) {
                    if (letras[indice][linha] & (0x10 >> coluna)) {
                        float px = x + i * 6 * esc + coluna * esc;
                        float py = y + linha * esc;
                        al_draw_filled_rectangle(px, py, px + esc, py + esc, cor);
                    }
                }
            }
        }
    }
}

void ampliar_tela(ALLEGRO_DISPLAY* janela) {
    float jw, jh, esc, w, h;

    al_set_target_backbuffer(janela);
    jw = (float)al_get_display_width(janela);
    jh = (float)al_get_display_height(janela);

    esc = jw / LARGURA;
    if (jh / ALTURA < esc) esc = jh / ALTURA;
    w = LARGURA * esc;
    h = ALTURA * esc;

    al_clear_to_color(al_map_rgb(0, 0, 0));
    al_draw_scaled_bitmap(tela, 0, 0, LARGURA, ALTURA, (jw - w) / 2.0f, (jh - h) / 2.0f, w, h, 0);
    al_flip_display();
}

void alternar_tela_cheia(ALLEGRO_DISPLAY* janela) {
    al_toggle_display_flag(janela, ALLEGRO_FULLSCREEN_WINDOW, !(al_get_display_flags(janela) & ALLEGRO_FULLSCREEN_WINDOW));
}

int colide(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2) {
    if (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2) {
        return 1;
    }
    return 0;
}

int colide_pes(Jogador* p, Retangulo r) {
    return colide(p->x, p->y + p->h - 10, p->w, 10, r.x, r.y, r.w, r.h);
}

Retangulo area_golpe(Jogador* p) {
    Retangulo r = { 0, 0, 0, 0 };
    float alcance = ALCANCE_GOLPE;
    if (p->ferramenta == 0 && fabricada[FERR_ESPADA]) alcance += BONUS_ALCANCE;

    if (p->dir == 0) { r.x = p->x;           r.y = p->y + p->h;      r.w = p->w;   r.h = alcance; }
    if (p->dir == 1) { r.x = p->x + p->w;    r.y = p->y;             r.w = alcance; r.h = p->h; }
    if (p->dir == 2) { r.x = p->x;           r.y = p->y - alcance;   r.w = p->w;   r.h = alcance; }
    if (p->dir == 3) { r.x = p->x - alcance; r.y = p->y;             r.w = alcance; r.h = p->h; }
    return r;
}

int bateu(float x, float y, int w, int h, Retangulo obst[], int n_obst, Minerio minerios[], int usa_minerios) {
    int i;
    for (i = 0; i < n_obst; i++) {
        if (colide(x, y, w, h, obst[i].x, obst[i].y, obst[i].w, obst[i].h)) return 1;
    }
    if (usa_minerios) {
        for (i = 0; i < NUM_VEIOS; i++) {
            if (minerios[i].ativo && colide(x, y, w, h, minerios[i].x, minerios[i].y, TAM_VEIO, TAM_VEIO)) return 1;
        }
    }
    return 0;
}

void add_obst(Retangulo lista[], int* n, float x, float y, float w, float h) {
    if (*n >= MAX_OBST) return;
    lista[*n].x = x;
    lista[*n].y = y;
    lista[*n].w = w;
    lista[*n].h = h;
    (*n)++;
}

void add_obj(Objeto lista[], int* n, ALLEGRO_BITMAP* img, float sx, float sy, float sw, float sh,
    float dx, float dy, float esc, float base_y) {
    if (*n >= MAX_OBJ) return;
    lista[*n].img = img;
    lista[*n].sx = sx;
    lista[*n].sy = sy;
    lista[*n].sw = sw;
    lista[*n].sh = sh;
    lista[*n].dx = dx;
    lista[*n].dy = dy;
    lista[*n].esc = esc;
    lista[*n].base_y = base_y;
    (*n)++;
}

void desenhar_objetos(Objeto lista[], int n, float pes_y, int depois) {
    int i;
    for (i = 0; i < n; i++) {
        int atras = (lista[i].base_y <= pes_y);
        if ((!depois && atras) || (depois && !atras)) {
            al_draw_scaled_bitmap(lista[i].img, lista[i].sx, lista[i].sy, lista[i].sw, lista[i].sh,
                lista[i].dx, lista[i].dy, lista[i].sw * lista[i].esc, lista[i].sh * lista[i].esc, 0);
        }
    }
}

ALLEGRO_BITMAP* carregar(const char* arquivo) {
    ALLEGRO_BITMAP* b = al_load_bitmap(arquivo);
    if (!b) printf("ERRO: nao foi possivel carregar %s\n", arquivo);
    return b;
}

int dano_espada() {
    if (fabricada[FERR_ESPADA]) return DANO_ESPADA_REF;
    return DANO_ESPADA;
}

void levar_dano(Jogador* p, int dano) {
    p->invulneravel = 60;
    p->vida -= dano;
}

Retangulo area_escudo(Jogador* p) {
    Retangulo r = { 0, 0, 0, 0 };
    float esp = 20;
    if (p->dir == 0) { r.x = p->x - 6;             r.y = p->y + p->h - 6;   r.w = p->w + 12; r.h = esp; }
    if (p->dir == 1) { r.x = p->x + p->w - 6;      r.y = p->y + 10;         r.w = esp;       r.h = p->h - 10; }
    if (p->dir == 2) { r.x = p->x - 6;             r.y = p->y - esp + 6;    r.w = p->w + 12; r.h = esp; }
    if (p->dir == 3) { r.x = p->x - esp + 6;       r.y = p->y + 10;         r.w = esp;       r.h = p->h - 10; }
    return r;
}

int escudo_bloqueia(Jogador* p, Flecha* f) {
    int fx = 0, fy = 0;
    if (p->dir == 0) fy = 1;
    if (p->dir == 1) fx = 1;
    if (p->dir == 2) fy = -1;
    if (p->dir == 3) fx = -1;
    return (f->vx * fx + f->vy * fy) < 0;
}

int escudo_acerta(Jogador* p, Flecha* f) {
    Retangulo e;
    if (escudo_ativo <= 0) return 0;
    e = area_escudo(p);
    if (!colide(f->x - 3, f->y - 3, 6, 6, e.x, e.y, e.w, e.h)) return 0;
    return escudo_bloqueia(p, f);
}

void refletir_flecha(Flecha* f) {
    int i, melhor = -1;
    float dmin = 1000000.0f, dx = 0, dy = 0, dist;

    for (i = 0; i < NUM_ESQ; i++) {
        float ex, ey, d;
        if (esqueletos[i].vida <= 0) continue;
        ex = (esqueletos[i].x + ESQ_W / 2.0f) - f->x;
        ey = (esqueletos[i].y + ESQ_H / 2.0f) - f->y;
        d = ex * ex + ey * ey;
        if (d < dmin) { dmin = d; melhor = i; dx = ex; dy = ey; }
    }

    if (melhor >= 0 && dmin > 1.0f) {
        dist = sqrtf(dmin);
        f->vx = dx / dist * FLECHA_VEL * 1.5f;
        f->vy = dy / dist * FLECHA_VEL * 1.5f;
    }
    else {
        f->vx = -f->vx;
        f->vy = -f->vy;
    }
    f->refletida = 1;
}

void golpear_inimigos(Retangulo g, int d) {
    int i;

    for (i = 0; i < NUM_SLIMES; i++) {
        if (slimes[i].vida > 0 && colide(g.x, g.y, g.w, g.h, slimes[i].x, slimes[i].y, SLIME_W, SLIME_H)) {
            slimes[i].vida -= d;
            slimes[i].dano = 12;
        }
    }
    for (i = 0; i < NUM_ESQ; i++) {
        if (esqueletos[i].vida > 0 && colide(g.x, g.y, g.w, g.h, esqueletos[i].x, esqueletos[i].y, ESQ_W, ESQ_H)) {
            esqueletos[i].vida -= d;
            esqueletos[i].dano = 12;
        }
    }
    for (i = 0; i < NUM_MORCEGOS; i++) {
        if (morcegos[i].vida > 0 && colide(g.x, g.y, g.w, g.h, morcegos[i].x, morcegos[i].y, MORCEGO_W, MORCEGO_H)) {
            morcegos[i].vida -= d;
            morcegos[i].dano = 12;
            morcegos[i].recuo = 25;
        }
    }
    for (i = 0; i < NUM_GOLEMS; i++) {
        if (golens[i].vida > 0 && colide(g.x, g.y, g.w, g.h, golens[i].x, golens[i].y, GOLEM_W, GOLEM_H)) {
            golens[i].vida -= d;
            golens[i].dano = 12;
        }
    }
}

void usar_escudo() {
    if (!fabricada[FERR_ESCUDO]) return;
    if (escudo_ativo > 0 || escudo_recarga > 0) return;
    escudo_ativo = ESCUDO_DURACAO;
}

void usar_raio(Jogador* p) {
    Retangulo r;
    int i;

    if (!fabricada[FERR_RAIO] || raio_recarga > 0) return;

    raio_ax = p->x + p->w / 2.0f;
    raio_ay = p->y + p->h / 2.0f;
    raio_bx = raio_ax;
    raio_by = raio_ay;
    if (p->dir == 0) raio_by = CAV_Y_MAX;
    if (p->dir == 1) raio_bx = CAV_X_MAX;
    if (p->dir == 2) raio_by = CAV_Y_MIN;
    if (p->dir == 3) raio_bx = CAV_X_MIN;

    r.x = fminf(raio_ax, raio_bx) - RAIO_LARGURA / 2.0f;
    r.y = fminf(raio_ay, raio_by) - RAIO_LARGURA / 2.0f;
    r.w = fabsf(raio_bx - raio_ax) + RAIO_LARGURA;
    r.h = fabsf(raio_by - raio_ay) + RAIO_LARGURA;

    golpear_inimigos(r, RAIO_DANO);

    for (i = 0; i < NUM_FLECHAS; i++) {
        if (flechas[i].ativa && colide(r.x, r.y, r.w, r.h, flechas[i].x - 3, flechas[i].y - 3, 6, 6)) flechas[i].ativa = 0;
    }
    for (i = 0; i < NUM_PROJ_BOSS; i++) {
        if (proj_boss[i].ativa && colide(r.x, r.y, r.w, r.h, proj_boss[i].x - 5, proj_boss[i].y - 5, 10, 10)) proj_boss[i].ativa = 0;
    }

    raio_tempo = RAIO_VISIVEL;
    raio_recarga = RAIO_RECARGA;
}

void atualizar_ferramentas() {
    if (escudo_ativo > 0) {
        escudo_ativo--;
        if (escudo_ativo == 0) escudo_recarga = ESCUDO_RECARGA;
    }
    else if (escudo_recarga > 0) {
        escudo_recarga--;
    }
    if (raio_recarga > 0) raio_recarga--;
    if (raio_tempo > 0) raio_tempo--;
}

int perto_fornalha(Jogador* p) {
    return colide(p->x, p->y, p->w, p->h, FORN_X, FORN_Y, FORN_W, FORN_H);
}

int pode_fabricar(int r) {
    Receita* rc = &receitas[r];
    if (coletados[rc->elemento] < rc->custo) return 0;
    if (rc->elemento2 >= 0 && coletados[rc->elemento2] < rc->custo2) return 0;
    return 1;
}

void fabricar(int r) {
    Receita* rc = &receitas[r];

    if (fabricada[r]) {
        snprintf(msg_craft, 80, "VOCE JA FABRICOU: %s", rc->nome);
    }
    else if (!pode_fabricar(r)) {
        snprintf(msg_craft, 80, "FALTAM MINERIOS PARA: %s", rc->nome);
    }
    else {
        coletados[rc->elemento] -= rc->custo;
        if (rc->elemento2 >= 0) coletados[rc->elemento2] -= rc->custo2;
        fabricada[r] = 1;
        snprintf(msg_craft, 80, "FABRICADO: %s!", rc->nome);
    }
}

void desenhar_menu_craft() {
    int i;
    char txt[100];
    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);

    al_draw_filled_rectangle(240, 100, 1040, 600, al_map_rgba(10, 8, 14, 240));
    al_draw_rectangle(240, 100, 1040, 600, al_map_rgb(214, 160, 32), 4);
    desenhar_texto("FORNALHA - FABRICAR", LARGURA / 2, 120, 4, al_map_rgb(255, 220, 80), 1);
    desenhar_texto("AS FERRAMENTAS AJUDAM MAS NAO SAO OBRIGATORIAS", LARGURA / 2, 170, 2, al_map_rgb(140, 210, 255), 1);

    for (i = 0; i < NUM_FERR; i++) {
        Receita* rc = &receitas[i];
        float y0 = 210.0f + i * 82;
        const char* status;
        ALLEGRO_COLOR cor_status;

        al_draw_filled_rectangle(265, y0, 1015, y0 + 74, al_map_rgba(40, 36, 50, 255));
        al_draw_rectangle(265, y0, 1015, y0 + 74, al_map_rgb(90, 84, 100), 2);

        snprintf(txt, sizeof(txt), "%d - %s", i + 1, rc->nome);
        desenhar_texto(txt, 280, y0 + 6, 3, branco, 0);
        desenhar_texto(rc->efeito, 280, y0 + 34, 2, al_map_rgb(200, 200, 210), 0);

        snprintf(txt, sizeof(txt), "CUSTO: %dX %s (TEM %d)", rc->custo,
            elementos[rc->elemento].simbolo, coletados[rc->elemento]);
        if (rc->elemento2 >= 0) {
            size_t n = strlen(txt);
            snprintf(txt + n, sizeof(txt) - n, " + %dX %s (TEM %d)", rc->custo2,
                elementos[rc->elemento2].simbolo, coletados[rc->elemento2]);
        }
        desenhar_texto(txt, 280, y0 + 54, 2, al_map_rgb(elementos[rc->elemento].r, elementos[rc->elemento].g, elementos[rc->elemento].b), 0);

        if (fabricada[i]) { status = "FABRICADO";       cor_status = al_map_rgb(110, 220, 110); }
        else if (pode_fabricar(i)) { status = "PRONTO";  cor_status = al_map_rgb(255, 220, 110); }
        else { status = "FALTAM MINERIOS"; cor_status = al_map_rgb(255, 115, 100); }
        desenhar_texto(status, 1000.0f - (float)strlen(status) * 12, y0 + 8, 2, cor_status, 0);
    }

    desenhar_texto(msg_craft, LARGURA / 2, 480, 3, al_map_rgb(255, 220, 110), 1);
    desenhar_texto("1 A 3 - FABRICAR   F OU ESC - FECHAR", LARGURA / 2, 550, 2, branco, 1);
}

void desenhar_jogador(Jogador* p) {
    int flip = 0;
    int linha = p->linha, coluna = p->coluna, frame;

    if (p->invulneravel % 10 >= 5) return;
    if (p->dir == 3) flip = ALLEGRO_FLIP_HORIZONTAL;

    if (p->tempo_ataque > 0) {
        frame = (p->tempo_ataque > 8) ? 0 : 1;

        if (p->ferramenta == 1) {
            int linha_acao = 0;
            if (p->dir == 0) linha_acao = 1;
            if (p->dir == 2) linha_acao = 2;
            al_draw_scaled_bitmap(img_player_acoes, frame * 48, linha_acao * 48, 48, 48,
                p->x - 54, p->y - 38, 144, 144, flip);
            return;
        }

        coluna = frame;
        if (p->dir == 1 || p->dir == 3) linha = 7;
        else if (p->dir == 2) linha = 8;
        else linha = 6;
    }

    al_draw_scaled_bitmap(img_player, coluna * 32, linha * 32, 32, 32, p->x - 30, p->y - 14, 96, 96, flip);
}

void desenhar_equipamentos(Jogador* p) {
    float cx = p->x + p->w / 2.0f;
    float sx = cx, sy = p->y + 40;

    if (p->invulneravel % 10 >= 5) return;

    if (escudo_ativo > 0) {
        ALLEGRO_COLOR cor = (escudo_brilho > 0) ? al_map_rgb(255, 240, 150) : al_map_rgb(60, 110, 220);
        if (p->dir == 0) { sx = cx;              sy = p->y + p->h + 4; }
        if (p->dir == 1) { sx = p->x + p->w + 6; sy = p->y + 36; }
        if (p->dir == 3) { sx = p->x - 6;        sy = p->y + 36; }
        if (p->dir == 2) { sx = cx;              sy = p->y + 20; }
        al_draw_filled_rectangle(sx - 11, sy - 14, sx + 11, sy + 14, cor);
        al_draw_rectangle(sx - 11, sy - 14, sx + 11, sy + 14, al_map_rgb(230, 230, 255), 2);
    }
}

void desenhar_slime(Slime* s) {
    if (s->dano > 0) {
        al_draw_tinted_bitmap_region(img_slime, al_map_rgba(255, 50, 50, 255),
            s->frame * 64, 0, 64, 64, s->x - 16, s->y - 20, 0);
    }
    else {
        al_draw_bitmap_region(img_slime, s->frame * 64, 0, 64, 64, s->x - 16, s->y - 20, 0);
    }
    al_draw_filled_rectangle(s->x - 4, s->y - 14, s->x + 36, s->y - 9, al_map_rgb(100, 0, 0));
    al_draw_filled_rectangle(s->x - 4, s->y - 14, s->x - 4 + 40 * s->vida / SLIME_VIDA, s->y - 9, al_map_rgb(0, 230, 0));
}

void desenhar_esqueleto(Esqueleto* e) {
    int ld = (e->dir == 0) ? 0 : (e->dir == 2 ? 2 : 1);
    int flip = (e->dir == 3) ? ALLEGRO_FLIP_HORIZONTAL : 0;
    int linha, coluna;

    if (e->dano > 0) { linha = 7 + ld; coluna = (e->dano / 3) % 2; }
    else if (e->tempo_tiro > 0) { linha = 10 + ld; coluna = 2; }
    else if (e->andando) { linha = 3 + ld; coluna = e->frame; }
    else { linha = ld; coluna = e->frame; }

    if (img_esq) {
        al_draw_scaled_bitmap(img_esq, coluna * 32, linha * 32, 32, 32, e->x - 30, e->y - 18, 96, 96, flip);
    }
    else {
        ALLEGRO_COLOR cor = (e->dano > 0) ? al_map_rgb(255, 80, 80) : al_map_rgb(225, 225, 215);
        al_draw_filled_rectangle(e->x, e->y + 14, e->x + ESQ_W, e->y + ESQ_H, cor);
        al_draw_filled_circle(e->x + ESQ_W / 2.0f, e->y + 10, 12, cor);
        al_draw_filled_rectangle(e->x + 8, e->y + 6, e->x + 14, e->y + 12, al_map_rgb(20, 20, 20));
        al_draw_filled_rectangle(e->x + 22, e->y + 6, e->x + 28, e->y + 12, al_map_rgb(20, 20, 20));
    }

    al_draw_filled_rectangle(e->x - 2, e->y - 6, e->x + 38, e->y - 1, al_map_rgb(100, 0, 0));
    al_draw_filled_rectangle(e->x - 2, e->y - 6, e->x - 2 + 40 * e->vida / ESQ_VIDA, e->y - 1, al_map_rgb(0, 230, 0));
}

void desenhar_morcego(Morcego* m) {
    float cx = m->x + MORCEGO_W / 2.0f, cy = m->y + MORCEGO_H / 2.0f;
    float asa = (m->frame == 0) ? -10.0f : 9.0f;
    ALLEGRO_COLOR cor = (m->dano > 0) ? al_map_rgb(255, 80, 80) : al_map_rgb(80, 56, 104);

    al_draw_filled_triangle(cx - 5, cy - 2, cx - MORCEGO_W / 2.0f - 8, cy + asa, cx - 5, cy + 8, cor);
    al_draw_filled_triangle(cx + 5, cy - 2, cx + MORCEGO_W / 2.0f + 8, cy + asa, cx + 5, cy + 8, cor);
    al_draw_filled_circle(cx, cy, 9, cor);
    al_draw_filled_triangle(cx - 7, cy - 6, cx - 3, cy - 7, cx - 7, cy - 15, cor);
    al_draw_filled_triangle(cx + 7, cy - 6, cx + 3, cy - 7, cx + 7, cy - 15, cor);
    al_draw_filled_circle(cx - 3, cy - 2, 2, al_map_rgb(255, 60, 60));
    al_draw_filled_circle(cx + 3, cy - 2, 2, al_map_rgb(255, 60, 60));

    al_draw_filled_rectangle(m->x - 2, m->y - 18, m->x + 32, m->y - 14, al_map_rgb(100, 0, 0));
    al_draw_filled_rectangle(m->x - 2, m->y - 18, m->x - 2 + 34 * m->vida / MORCEGO_VIDA, m->y - 14, al_map_rgb(0, 230, 0));
}

void desenhar_golem(Golem* g) {
    float x = g->x, y = g->y;
    float balanco = (g->andando && g->frame == 1) ? 3.0f : 0.0f;
    ALLEGRO_COLOR pedra = (g->dano > 0) ? al_map_rgb(230, 90, 90) : al_map_rgb(112, 112, 124);
    ALLEGRO_COLOR escura = (g->dano > 0) ? al_map_rgb(160, 50, 50) : al_map_rgb(64, 64, 76);

    al_draw_filled_ellipse(x + GOLEM_W / 2.0f, y + GOLEM_H, 30, 7, al_map_rgba(0, 0, 0, 90));
    al_draw_filled_rectangle(x + 8, y + 46, x + 24, y + GOLEM_H, escura);
    al_draw_filled_rectangle(x + 32, y + 46, x + 48, y + GOLEM_H, escura);
    al_draw_filled_rectangle(x - 8, y + 16 + balanco, x + 6, y + 44 + balanco, pedra);
    al_draw_filled_rectangle(x + GOLEM_W - 6, y + 16 - balanco, x + GOLEM_W + 8, y + 44 - balanco, pedra);
    al_draw_filled_rectangle(x + 4, y + 14, x + GOLEM_W - 4, y + 50, pedra);
    al_draw_filled_rectangle(x + 14, y, x + GOLEM_W - 14, y + 18, pedra);
    al_draw_rectangle(x + 4, y + 14, x + GOLEM_W - 4, y + 50, escura, 2);
    al_draw_rectangle(x + 14, y, x + GOLEM_W - 14, y + 18, escura, 2);
    al_draw_line(x + 20, y + 22, x + 28, y + 36, escura, 2);
    al_draw_line(x + 28, y + 36, x + 24, y + 46, escura, 2);
    al_draw_filled_rectangle(x + 19, y + 6, x + 25, y + 11, al_map_rgb(255, 150, 30));
    al_draw_filled_rectangle(x + 31, y + 6, x + 37, y + 11, al_map_rgb(255, 150, 30));

    al_draw_filled_rectangle(x - 4, y - 10, x + GOLEM_W + 4, y - 4, al_map_rgb(100, 0, 0));
    al_draw_filled_rectangle(x - 4, y - 10, x - 4 + (GOLEM_W + 8) * g->vida / GOLEM_VIDA, y - 4, al_map_rgb(0, 230, 0));
}

void desenhar_raio() {
    int k, passos;
    float dx, dy, comp, ux, uy, nx, ny;
    float a1x, a1y, a2x, a2y;
    ALLEGRO_COLOR amarelo = al_map_rgb(255, 230, 60);
    ALLEGRO_COLOR azul = al_map_rgb(90, 190, 255);

    if (raio_tempo <= 0) return;

    dx = raio_bx - raio_ax;
    dy = raio_by - raio_ay;
    comp = sqrtf(dx * dx + dy * dy);
    if (comp < 1.0f) return;
    ux = dx / comp;
    uy = dy / comp;
    nx = -uy;
    ny = ux;
    passos = (int)(comp / 30.0f);

    a1x = a2x = raio_ax;
    a1y = a2y = raio_ay;
    for (k = 1; k <= passos; k++) {
        float lado = (k % 2) ? 9.0f : -9.0f;
        float px = raio_ax + ux * k * 30.0f;
        float py = raio_ay + uy * k * 30.0f;
        float x1 = px + nx * lado, y1 = py + ny * lado;
        float x2 = px - nx * lado, y2 = py - ny * lado;
        al_draw_line(a1x, a1y, x1, y1, amarelo, 5);
        al_draw_line(a2x, a2y, x2, y2, azul, 3);
        a1x = x1; a1y = y1;
        a2x = x2; a2y = y2;
    }
    al_draw_line(a1x, a1y, raio_bx, raio_by, amarelo, 5);
    al_draw_line(a2x, a2y, raio_bx, raio_by, azul, 3);

    al_draw_filled_circle(raio_ax, raio_ay, 13, amarelo);
    al_draw_filled_circle(raio_ax, raio_ay, 7, azul);
    al_draw_filled_circle(raio_bx, raio_by, 10, azul);
    al_draw_circle(raio_bx, raio_by, 10, amarelo, 3);
}

void desenhar_regiao(ALLEGRO_BITMAP* bmp, float sx, float sy, float sw, float sh, float dx, float dy, float esc) {
    al_draw_scaled_bitmap(bmp, sx, sy, sw, sh, dx, dy, sw * esc, sh * esc, 0);
}

void desenhar_patch(ALLEGRO_BITMAP* tileset, float x, float y, int cols, int linhas) {
    int r, c;
    for (r = 0; r < linhas; r++) {
        for (c = 0; c < cols; c++) {
            int sx = (c == 0) ? 0 : (c == cols - 1 ? 2 : 1);
            int sy = (r == 0) ? 0 : (r == linhas - 1 ? 2 : 1);
            desenhar_regiao(tileset, sx * 16, sy * 16, 16, 16, x + c * TILE, y + r * TILE, 3);
        }
    }
}

int celula_livre(int cx, int cy) {
    int px = cx * TILE, py = cy * TILE;
    if (py + TILE > CAMINHO_Y - 8 && py < CAMINHO_Y + 3 * TILE + 8) return 0;
    if (px + TILE > LAGO_X - TILE && px < LAGO_X + (LAGO_COLS + 1) * TILE &&
        py + TILE > LAGO_Y - TILE && py < LAGO_Y + (LAGO_LINHAS + 1) * TILE) return 0;
    if (px + TILE > 30 && px < 350 && py + TILE > 50 && py < 460) return 0;
    if (px + TILE > 470 && px < 600 && py + TILE > 260 && py < 360) return 0;
    if (px >= 840 && px < 930 && py >= 270 && py < 390) return 0;
    if (px > 1000 && py < 180) return 0;
    return 1;
}

void desenhar_chao_mapa() {
    int xx, yy, cx, cy;

    for (yy = 0; yy < ALTURA; yy += TILE) {
        for (xx = 0; xx < LARGURA; xx += TILE) {
            desenhar_regiao(img_grama, 0, 0, 16, 16, (float)xx, (float)yy, 3);
        }
    }

    for (cy = 0; cy < ALTURA / TILE; cy++) {
        for (cx = 0; cx < LARGURA / TILE + 1; cx++) {
            int v, variacao;
            if (!celula_livre(cx, cy)) continue;
            v = (cx * 7 + cy * 13 + cx * cy) % 23;
            variacao = (cx + cy) % 3;
            if (v == 0) desenhar_regiao(img_decor, variacao * 16, 0, 16, 16, (float)(cx * TILE), (float)(cy * TILE), 3);
            if (v == 1) desenhar_regiao(img_decor, variacao * 16, 16, 16, 16, (float)(cx * TILE), (float)(cy * TILE), 3);
            if (v == 2) desenhar_regiao(img_decor, (variacao % 2) * 16, 128, 16, 16, (float)(cx * TILE), (float)(cy * TILE), 3);
        }
    }

    desenhar_patch(img_caminho, -TILE, CAMINHO_Y, LARGURA / TILE + 3, 3);

    desenhar_patch(img_agua, LAGO_X, LAGO_Y, LAGO_COLS, LAGO_LINHAS);
    desenhar_regiao(img_agua, 0, 80, 16, 16, LAGO_X + 2 * TILE, LAGO_Y + 1 * TILE, 3);
    desenhar_regiao(img_agua, 16, 80, 16, 16, LAGO_X + 4 * TILE, LAGO_Y + 2 * TILE, 3);
    desenhar_regiao(img_agua, 32, 80, 16, 16, LAGO_X + 3 * TILE, LAGO_Y + 2 * TILE, 3);
}

void desenhar_placa(Retangulo r, int seta) {
    float cx = r.x + r.w / 2.0f;
    float pe = r.y + r.h / 2.0f + 24.0f;
    ALLEGRO_COLOR madeira = al_map_rgb(150, 100, 52);
    ALLEGRO_COLOR escura = al_map_rgb(86, 54, 26);
    ALLEGRO_COLOR claro = al_map_rgb(245, 235, 210);

    al_draw_filled_ellipse(cx, pe, 16, 5, al_map_rgba(0, 0, 0, 90));
    al_draw_filled_rectangle(cx - 3, pe - 28, cx + 3, pe, escura);
    al_draw_filled_rectangle(cx - 20, pe - 50, cx + 20, pe - 26, madeira);
    al_draw_rectangle(cx - 20, pe - 50, cx + 20, pe - 26, escura, 2.0f);

    if (seta == 0) {
        al_draw_filled_rectangle(cx - 10, pe - 40, cx + 12, pe - 36, claro);
        al_draw_filled_triangle(cx - 16, pe - 38, cx - 8, pe - 45, cx - 8, pe - 31, claro);
    }
    else {
        al_draw_filled_rectangle(cx - 12, pe - 40, cx + 10, pe - 36, claro);
        al_draw_filled_triangle(cx + 16, pe - 38, cx + 8, pe - 45, cx + 8, pe - 31, claro);
    }
}

void desenhar_fundo_caverna(Retangulo obst[]) {
    int k;
    if (nivel == 0) al_clear_to_color(al_map_rgb(48, 42, 52));
    else if (nivel == 1) al_clear_to_color(al_map_rgb(40, 40, 62));
    else if (nivel == 2) al_clear_to_color(al_map_rgb(38, 52, 50));
    else if (nivel == 3) al_clear_to_color(al_map_rgb(60, 40, 40));
    else al_clear_to_color(al_map_rgb(42, 28, 58));

    for (k = 0; k < 80; k++) {
        float px = (float)((k * 149) % LARGURA);
        float py = (float)(200 + (k * 83) % 430);
        al_draw_filled_rectangle(px, py, px + 6, py + 4, al_map_rgb(70, 64, 70));
    }

    al_draw_filled_ellipse(560, 560, 42, 14, al_map_rgb(30, 50, 70));
    al_draw_ellipse(560, 560, 42, 14, al_map_rgb(80, 110, 130), 1);
    al_draw_filled_ellipse(1000, 330, 36, 12, al_map_rgb(30, 50, 70));
    al_draw_ellipse(1000, 330, 36, 12, al_map_rgb(80, 110, 130), 1);
    al_draw_filled_ellipse(260, 430, 34, 11, al_map_rgb(30, 50, 70));
    al_draw_ellipse(260, 430, 34, 11, al_map_rgb(80, 110, 130), 1);

    for (k = 0; k < 5; k++) {
        al_draw_filled_rectangle(obst[k].x, obst[k].y, obst[k].x + obst[k].w, obst[k].y + obst[k].h, al_map_rgb(20, 18, 24));
    }
    al_draw_filled_rectangle(0, 194, LARGURA, 200, al_map_rgb(70, 64, 78));
    al_draw_filled_rectangle(0, 630, LARGURA, 636, al_map_rgb(70, 64, 78));

    for (k = 0; k < 32; k++) {
        float x = (float)(k * 40 + 20);
        float comp = (float)(15 + (k * 7) % 25);
        al_draw_filled_triangle(x - 8, 200, x + 8, 200, x, 200 + comp, al_map_rgb(60, 56, 68));
    }
    for (k = 0; k < 32; k++) {
        float x = (float)(k * 40 + 30);
        float comp = (float)(10 + (k * 5) % 20);
        al_draw_filled_triangle(x - 7, 630, x + 7, 630, x, 630 - comp, al_map_rgb(60, 56, 68));
    }
}

void add_decor_cav(Objeto lista[], int* n, Retangulo obst[], int* n_obst, int img, float cx, float base_y, float esc, int solido) {
    float bw = (float)al_get_bitmap_width(img_cav[img]);
    float bh = (float)al_get_bitmap_height(img_cav[img]);
    float w = bw * esc, h = bh * esc;
    float x = cx - w / 2.0f;
    float y = base_y - h * 0.92f;

    if (solido) {
        add_obst(obst, n_obst, x + w * 0.25f, y + h * 0.62f, w * 0.5f, h * 0.30f);
        add_obj(lista, n, img_cav[img], 0, 0, bw, bh, x, y, esc, base_y);
    }
    else {
        add_obj(lista, n, img_cav[img], 0, 0, bw, bh, x, y, esc, y + h * 0.4f);
    }
}

void desenhar_veio(Minerio* m) {
    Elemento* e = &elementos[m->elemento];
    float x = m->x, y = m->y;
    int dano = 3 - m->vida;
    char* simb = (char*)e->simbolo;
    float larg = (float)strlen(simb) * 12 + 10;
    float cx = x + TAM_VEIO / 2.0f;
    ALLEGRO_COLOR cor = al_map_rgb(e->r, e->g, e->b);
    ALLEGRO_COLOR rach = al_map_rgb(20, 16, 22);

    al_draw_filled_ellipse(cx, y + TAM_VEIO - 4, 26, 7, al_map_rgba(0, 0, 0, 90));
    al_draw_filled_rounded_rectangle(x, y, x + TAM_VEIO, y + TAM_VEIO - 6, 12, 12, al_map_rgb(104, 104, 116));
    al_draw_filled_rectangle(x + 8, y + 10, x + 26, y + 22, cor);
    al_draw_filled_rectangle(x + 32, y + 26, x + 50, y + 40, cor);
    al_draw_filled_rectangle(x + 14, y + 36, x + 24, y + 46, cor);

    if (dano >= 1) al_draw_line(x + 30, y + 16, x + 36, y + 32, rach, 2);
    if (dano >= 2) al_draw_line(x + 36, y + 32, x + 46, y + 38, rach, 2);

    al_draw_filled_rectangle(cx - larg / 2, y - 22, cx + larg / 2, y + 2, al_map_rgba(15, 12, 20, 210));
    desenhar_texto(simb, cx, y - 17, 2, al_map_rgb(255, 255, 255), 1);
}

void avisar(int tipo, int tempo, const char* linha1, const char* linha2) {
    snprintf(aviso[0], 80, "%s", linha1);
    snprintf(aviso[1], 80, "%s", linha2);
    aviso_tipo = tipo;
    aviso_t = tempo;
}

void texto_missao(char* buf, int tam) {
    Elemento* e = &elementos[alvo_nivel[nivel]];
    if (tipo_pista[nivel] == 0)      snprintf(buf, tam, "COLETE %dX: %s", MISSAO_META, e->nome);
    else if (tipo_pista[nivel] == 1) snprintf(buf, tam, "COLETE %dX: %s", MISSAO_META, e->uso);
    else                             snprintf(buf, tam, "COLETE %dX: NUMERO ATOMICO %d", MISSAO_META, e->numero);
}

void coletar(Minerio* m, Jogador* p) {
    char l1[80], l2[80], dica[60];
    Elemento* e = &elementos[m->elemento];
    Elemento* certo = &elementos[alvo_nivel[nivel]];

    m->ativo = 0;
    coletados[m->elemento]++;

    if (m->elemento == alvo_nivel[nivel]) {
        progresso[nivel]++;
        if (progresso[nivel] >= MISSAO_META && nivel < NUM_NIVEIS - 1 && nivel_max < nivel + 1) {
            nivel_max = nivel + 1;
        }
        snprintf(l1, sizeof(l1), "CERTO! %s - %s (%d)", e->simbolo, e->nome, e->numero);
        snprintf(l2, sizeof(l2), "%s", e->uso);
        avisar(0, 180, l1, l2);
    }
    else {
        erros[nivel]++;
        if (erros[nivel] >= 2)           snprintf(dica, sizeof(dica), "o simbolo comeca com %c", certo->simbolo[0]);
        else if (tipo_pista[nivel] == 1) snprintf(dica, sizeof(dica), "numero atomico %d", certo->numero);
        else                             snprintf(dica, sizeof(dica), "%s", certo->uso);

        snprintf(l1, sizeof(l1), "ERRADO: ISSO E %s - %s (%d)", e->simbolo, e->nome, e->numero);
        snprintf(l2, sizeof(l2), "DICA: %s", dica);
        avisar(1, 300, l1, l2);
    }
}

void limpar_flechas() {
    int i;
    for (i = 0; i < NUM_FLECHAS; i++) flechas[i].ativa = 0;
    for (i = 0; i < NUM_PROJ_BOSS; i++) proj_boss[i].ativa = 0;
}

void iniciar_boss() {
    int i;
    boss_vida = BOSS_VIDA;
    boss_x = 560;
    boss_y = 235;
    boss_dir = 1;
    boss_dano = 0;
    boss_anim = 0;
    boss_tempo_tiro = BOSS_TEMPO_TIRO;
    boss_tempo_pergunta = BOSS_PRIMEIRA;
    pergunta_aberta = 0;
    pergunta_atual = 0;
    n_usadas = 0;
    for (i = 0; i < NUM_PERGUNTAS; i++) perguntas_usadas[i] = 0;
}

void resetar_nivel() {
    float sx[NUM_SLIMES] = { 420, 760, 960, 980 };
    float sy[NUM_SLIMES] = { 300, 470, 270, 520 };
    float svel[NUM_SLIMES] = { 1.0f, 1.2f, 1.0f, 1.4f };
    float slim_e[NUM_SLIMES] = { 330, 620, 880, 900 };
    float slim_d[NUM_SLIMES] = { 620, 900, 1150, 1170 };
    float ex[NUM_ESQ] = { 410, 650, 1110 };
    float ey[NUM_ESQ] = { 318, 538, 348 };
    float bx[NUM_MORCEGOS] = { 500, 820, 1000 };
    float by[NUM_MORCEGOS] = { 350, 300, 420 };
    float gx[NUM_GOLEMS] = { 700, 1000 };
    float gy[NUM_GOLEMS] = { 470, 480 };
    float mx[NUM_VEIOS] = { 300, 540, 650, 880, 1040, 340 };
    float my[NUM_VEIOS] = { 430, 400, 340, 400, 360, 520 };
    int i, sorteados = 0;

    for (i = 0; i < NUM_SLIMES; i++) {
        slimes[i].x = sx[i];
        slimes[i].y = sy[i];
        slimes[i].vida = (nivel == 0) ? SLIME_VIDA : 0;
        slimes[i].dir = 1;
        slimes[i].vel = svel[i];
        slimes[i].lim_esq = slim_e[i];
        slimes[i].lim_dir = slim_d[i];
        slimes[i].frame = 0;
        slimes[i].contador = 0;
        slimes[i].dano = 0;
    }
    for (i = 0; i < NUM_ESQ; i++) {
        esqueletos[i].x = ex[i];
        esqueletos[i].y = ey[i];
        esqueletos[i].vida = (nivel == 1) ? ESQ_VIDA : 0;
        esqueletos[i].dir = 0;
        esqueletos[i].andando = 0;
        esqueletos[i].frame = 0;
        esqueletos[i].contador = 0;
        esqueletos[i].recarga = 60;
        esqueletos[i].tempo_tiro = 0;
        esqueletos[i].dano = 0;
    }
    for (i = 0; i < NUM_MORCEGOS; i++) {
        morcegos[i].x = bx[i];
        morcegos[i].y = by[i];
        morcegos[i].vida = (nivel == 2) ? MORCEGO_VIDA : 0;
        morcegos[i].dir = 1;
        morcegos[i].vel = MORCEGO_VEL;
        morcegos[i].onda = i * 2.0f;
        morcegos[i].recuo = 0;
        morcegos[i].frame = 0;
        morcegos[i].contador = 0;
        morcegos[i].dano = 0;
    }
    for (i = 0; i < NUM_GOLEMS; i++) {
        golens[i].x = gx[i];
        golens[i].y = gy[i];
        golens[i].vida = (nivel == 3) ? GOLEM_VIDA : 0;
        golens[i].andando = 0;
        golens[i].frame = 0;
        golens[i].contador = 0;
        golens[i].dano = 0;
    }
    limpar_flechas();

    for (i = 0; i < NUM_VEIOS; i++) {
        minerios[i].x = mx[i];
        minerios[i].y = my[i];
        minerios[i].vida = 3;
        minerios[i].ativo = 1;
        minerios[i].elemento = distratores[nivel][rand() % 2];
    }
    while (nivel != NIVEL_BOSS && sorteados < MISSAO_META) {
        int j = rand() % NUM_VEIOS;
        if (minerios[j].elemento != alvo_nivel[nivel]) {
            minerios[j].elemento = alvo_nivel[nivel];
            sorteados++;
        }
    }

    if (nivel == NIVEL_BOSS) {
        for (i = 0; i < NUM_VEIOS; i++) minerios[i].ativo = 0;
        iniciar_boss();
    }
}

void reiniciar_apos_morte(Jogador* p) {
    int j;
    for (j = 0; j < NUM_FERR; j++) fabricada[j] = 0;
    msg_craft[0] = '\0';
    p->vida = VIDA_MAX;
    p->x = 600;
    p->y = 450;
    p->invulneravel = 0;
    p->tempo_ataque = 0;
    morto = 0;
    nivel = 0;
    nivel_max = 0;
    aviso_t = 0;
    menu_craft = 0;
    pergunta_aberta = 0;
    escudo_ativo = 0;
    escudo_recarga = 0;
    raio_recarga = 0;
    raio_tempo = 0;
    for (j = 0; j < NUM_NIVEIS; j++) { progresso[j] = 0; erros[j] = 0; }
    for (j = 0; j < NUM_ELEMENTOS; j++) coletados[j] = 0;
    resetar_nivel();
}

void reiniciar_jogo_completo(Jogador* p) {
    int j;
    reiniciar_apos_morte(p);
    for (j = 0; j < NUM_FERR; j++) fabricada[j] = 0;
    msg_craft[0] = '\0';
    fim_jogo = 0;
}

void desencalhar(Jogador* p, Retangulo obst[], int n_obst) {
    int raio, dx, dy;
    float x0 = p->x, y0 = p->y;

    if (!bateu(p->x, p->y + p->h - 10, p->w, 10, obst, n_obst, minerios, 1)) return;

    for (raio = 8; raio <= 400; raio += 8) {
        for (dy = -raio; dy <= raio; dy += 8) {
            for (dx = -raio; dx <= raio; dx += 8) {
                float nx = x0 + dx, ny = y0 + dy;
                if (abs(dx) != raio && abs(dy) != raio) continue;
                if (nx < 80 || nx > 1100 || ny < 0 || ny + p->h > ALTURA) continue;
                if (!bateu(nx, ny + p->h - 10, p->w, 10, obst, n_obst, minerios, 1)) {
                    p->x = nx;
                    p->y = ny;
                    return;
                }
            }
        }
    }
}

void atualizar_slime(Slime* s, Jogador* p, Retangulo obst[], int n_obst, Minerio minerios[]) {
    float dx = (p->x + p->w / 2.0f) - (s->x + SLIME_W / 2.0f);
    float dy = (p->y + p->h / 2.0f) - (s->y + SLIME_H / 2.0f);
    float dist = sqrtf(dx * dx + dy * dy);
    int perseguindo = (dist < RAIO_PERSEGUIR && dist > 1.0f);
    float vx, vy;

    if (perseguindo) {
        vx = dx / dist * s->vel * 1.3f;
        vy = dy / dist * s->vel * 1.3f;
    }
    else {
        vx = s->vel * s->dir;
        vy = 0;
    }

    if (!bateu(s->x + vx, s->y, SLIME_W, SLIME_H, obst, n_obst, minerios, 1)) s->x += vx;
    else if (!perseguindo) s->dir = -s->dir;

    if (!bateu(s->x, s->y + vy, SLIME_W, SLIME_H, obst, n_obst, minerios, 1)) s->y += vy;

    if (!perseguindo) {
        if (s->x <= s->lim_esq) s->dir = 1;
        if (s->x >= s->lim_dir) s->dir = -1;
    }

    s->contador++;
    if (s->contador >= 10) {
        s->frame = (s->frame + 1) % 4;
        s->contador = 0;
    }
    if (s->dano > 0) s->dano--;
}

void atirar_flecha(Esqueleto* e, Jogador* p, Flecha flechas[]) {
    int i;
    float ox = e->x + ESQ_W / 2.0f, oy = e->y + ESQ_H / 2.0f - 4;
    float dx = (p->x + p->w / 2.0f) - ox, dy = (p->y + p->h / 2.0f) - oy;
    float dist = sqrtf(dx * dx + dy * dy);

    if (dist < 1.0f) return;
    for (i = 0; i < NUM_FLECHAS; i++) {
        if (!flechas[i].ativa) {
            flechas[i].ativa = 1;
            flechas[i].refletida = 0;
            flechas[i].x = ox;
            flechas[i].y = oy;
            flechas[i].vx = dx / dist * FLECHA_VEL;
            flechas[i].vy = dy / dist * FLECHA_VEL;
            return;
        }
    }
}

void atualizar_esqueleto(Esqueleto* e, Jogador* p, Retangulo obst[], int n_obst, Minerio minerios[], Flecha flechas[]) {
    float dx, dy, dist, vx = 0, vy = 0;

    if (e->vida <= 0) return;
    if (e->dano > 0) e->dano--;
    if (e->recarga > 0) e->recarga--;
    if (e->tempo_tiro > 0) e->tempo_tiro--;

    dx = (p->x + p->w / 2.0f) - (e->x + ESQ_W / 2.0f);
    dy = (p->y + p->h / 2.0f) - (e->y + ESQ_H / 2.0f);
    dist = sqrtf(dx * dx + dy * dy);
    e->andando = 0;

    if (dist < 380 && dist > 1) {
        if (fabsf(dx) > fabsf(dy)) e->dir = (dx > 0) ? 1 : 3;
        else e->dir = (dy > 0) ? 0 : 2;

        if (dist > 270) { vx = dx / dist * ESQ_VEL; vy = dy / dist * ESQ_VEL; }
        else if (dist < 150) { vx = -dx / dist * ESQ_VEL; vy = -dy / dist * ESQ_VEL; }

        if (!bateu(e->x + vx, e->y, ESQ_W, ESQ_H, obst, n_obst, minerios, 1)) e->x += vx;
        if (!bateu(e->x, e->y + vy, ESQ_W, ESQ_H, obst, n_obst, minerios, 1)) e->y += vy;
        if (vx != 0 || vy != 0) e->andando = 1;

        if (e->recarga == 0 && dist <= 340) {
            atirar_flecha(e, p, flechas);
            e->recarga = 100;
            e->tempo_tiro = 15;
        }
    }

    e->contador++;
    if (e->contador >= (e->andando ? 8 : 12)) {
        e->frame = (e->frame + 1) % 6;
        e->contador = 0;
    }
}

void atualizar_morcego(Morcego* m, Jogador* p) {
    float dx, dy, dist, ux = 0, uy = 0, lateral, vx, vy;

    if (m->vida <= 0) return;
    if (m->dano > 0) m->dano--;

    dx = (p->x + p->w / 2.0f) - (m->x + MORCEGO_W / 2.0f);
    dy = (p->y + p->h / 2.0f) - (m->y + MORCEGO_H / 2.0f);
    dist = sqrtf(dx * dx + dy * dy);
    if (dist > 1.0f) { ux = dx / dist; uy = dy / dist; }

    m->onda += 0.18f;
    lateral = sinf(m->onda) * 2.2f;

    if (m->recuo > 0) {
        ux = -ux;
        uy = -uy;
        m->recuo--;
    }

    if (dist < RAIO_MORCEGO || m->recuo > 0) {
        vx = ux * m->vel - uy * lateral;
        vy = uy * m->vel + ux * lateral;
    }
    else {
        vx = m->vel * 0.5f * m->dir;
        vy = sinf(m->onda) * 1.5f;
        if (m->x < 300) m->dir = 1;
        if (m->x > 1150) m->dir = -1;
    }

    m->x += vx;
    m->y += vy;

    if (m->x < 45) m->x = 45;
    if (m->x > 1235 - MORCEGO_W) m->x = (float)(1235 - MORCEGO_W);
    if (m->y < 215) m->y = 215;
    if (m->y > 625 - MORCEGO_H) m->y = (float)(625 - MORCEGO_H);

    m->contador++;
    if (m->contador >= 5) {
        m->frame = (m->frame + 1) % 2;
        m->contador = 0;
    }
}

void atualizar_golem(Golem* g, Jogador* p, Retangulo obst[], int n_obst, Minerio minerios[]) {
    float dx, dy, dist, vx = 0, vy = 0;

    if (g->vida <= 0) return;
    if (g->dano > 0) g->dano--;

    dx = (p->x + p->w / 2.0f) - (g->x + GOLEM_W / 2.0f);
    dy = (p->y + p->h / 2.0f) - (g->y + GOLEM_H / 2.0f);
    dist = sqrtf(dx * dx + dy * dy);
    g->andando = 0;

    if (dist < RAIO_GOLEM && dist > 1.0f) {
        vx = dx / dist * GOLEM_VEL;
        vy = dy / dist * GOLEM_VEL;
    }

    if (!bateu(g->x + vx, g->y, GOLEM_W, GOLEM_H, obst, n_obst, minerios, 1)) g->x += vx;
    if (!bateu(g->x, g->y + vy, GOLEM_W, GOLEM_H, obst, n_obst, minerios, 1)) g->y += vy;
    if (vx != 0 || vy != 0) g->andando = 1;

    g->contador++;
    if (g->contador >= 20) {
        g->frame = (g->frame + 1) % 2;
        g->contador = 0;
    }
}

void sortear_pergunta() {
    int i, n;

    if (n_usadas >= NUM_PERGUNTAS) {
        for (i = 0; i < NUM_PERGUNTAS; i++) perguntas_usadas[i] = 0;
        n_usadas = 0;
    }
    do {
        n = rand() % NUM_PERGUNTAS;
    } while (perguntas_usadas[n]);

    perguntas_usadas[n] = 1;
    n_usadas++;
    pergunta_atual = n;
    pergunta_aberta = 1;
}

void responder_pergunta(int escolha, Jogador* p) {
    Pergunta* q = &perguntas[pergunta_atual];
    char l2[80];

    if (escolha == q->correta) {
        boss_vida--;
        boss_dano = 30;
        avisar(0, 150, "CORRETO! O ALQUIMISTA PERDEU 1 DE VIDA", "");
    }
    else {
        p->vida--;
        p->invulneravel = 60;
        snprintf(l2, sizeof(l2), "RESPOSTA: %s", q->alt[q->correta]);
        avisar(1, 240, "ERROU! VOCE PERDEU 1 DE VIDA", l2);
    }
    pergunta_aberta = 0;
    boss_tempo_pergunta = BOSS_INTERVALO;
}

void atirar_projetil_boss(Jogador* p) {
    int i;
    float ox = boss_x + BOSS_W / 2.0f, oy = boss_y + 70;
    float dx = (p->x + p->w / 2.0f) - ox, dy = (p->y + p->h / 2.0f) - oy;
    float dist = sqrtf(dx * dx + dy * dy);

    if (dist < 1.0f) return;
    for (i = 0; i < NUM_PROJ_BOSS; i++) {
        if (!proj_boss[i].ativa) {
            proj_boss[i].ativa = 1;
            proj_boss[i].refletida = 0;
            proj_boss[i].x = ox;
            proj_boss[i].y = oy;
            proj_boss[i].vx = dx / dist * BOSS_PROJ_VEL;
            proj_boss[i].vy = dy / dist * BOSS_PROJ_VEL;
            return;
        }
    }
}

void atualizar_projeteis_boss(Jogador* p, Retangulo obst[], int n_obst) {
    int i;
    for (i = 0; i < NUM_PROJ_BOSS; i++) {
        if (!proj_boss[i].ativa) continue;
        proj_boss[i].x += proj_boss[i].vx;
        proj_boss[i].y += proj_boss[i].vy;

        if (proj_boss[i].x < 0 || proj_boss[i].x > LARGURA || proj_boss[i].y < 0 || proj_boss[i].y > ALTURA) {
            proj_boss[i].ativa = 0;
        }
        else if (bateu(proj_boss[i].x - 5, proj_boss[i].y - 5, 10, 10, obst, n_obst, minerios, 0)) {
            proj_boss[i].ativa = 0;
        }
        else if (escudo_acerta(p, &proj_boss[i])) {
            proj_boss[i].ativa = 0;
            escudo_brilho = 10;
        }
        else if (colide(proj_boss[i].x - 5, proj_boss[i].y - 5, 10, 10, p->x, p->y, p->w, p->h)) {
            if (p->invulneravel == 0) levar_dano(p, 1);
            proj_boss[i].ativa = 0;
        }
    }
}

void atualizar_boss(Jogador* p, Retangulo obst[], int n_obst) {
    if (boss_vida <= 0) return;

    boss_anim++;
    if (boss_dano > 0) boss_dano--;

    boss_x += BOSS_VEL * boss_dir;
    if (boss_x < 420) boss_dir = 1;
    if (boss_x > 800) boss_dir = -1;

    boss_tempo_tiro--;
    if (boss_tempo_tiro <= 0) {
        atirar_projetil_boss(p);
        boss_tempo_tiro = BOSS_TEMPO_TIRO;
    }
    atualizar_projeteis_boss(p, obst, n_obst);

    boss_tempo_pergunta--;
    if (boss_tempo_pergunta <= 0) sortear_pergunta();
}

void desenhar_boss() {
    float x = boss_x, y = boss_y + sinf(boss_anim * 0.08f) * 4.0f;
    float cx = x + BOSS_W / 2.0f;
    ALLEGRO_COLOR manto = (boss_dano > 0) ? al_map_rgb(220, 70, 70) : al_map_rgb(70, 36, 104);
    ALLEGRO_COLOR capuz = (boss_dano > 0) ? al_map_rgb(160, 40, 40) : al_map_rgb(36, 18, 58);
    ALLEGRO_COLOR verde = al_map_rgb(110, 255, 120);
    float bolha = sinf(boss_anim * 0.15f) * 4.0f;

    al_draw_filled_ellipse(cx, boss_y + BOSS_H, 52, 9, al_map_rgba(0, 0, 0, 100));

    al_draw_filled_triangle(cx, y + 24, x, y + BOSS_H, x + BOSS_W, y + BOSS_H, manto);
    al_draw_filled_circle(cx, y + 30, 27, capuz);
    al_draw_filled_circle(cx, y + 34, 16, al_map_rgb(5, 3, 10));
    al_draw_filled_circle(cx - 6, y + 32, 3, verde);
    al_draw_filled_circle(cx + 6, y + 32, 3, verde);

    desenhar_texto("Hg", cx, y + 78, 3, al_map_rgb(255, 220, 80), 1);

    al_draw_line(cx - 22, y + 66, x - 6, y + 84, capuz, 8);
    al_draw_line(cx + 22, y + 66, x + BOSS_W + 8, y + 56, capuz, 8);
    al_draw_filled_rectangle(x + BOSS_W + 4, y + 30, x + BOSS_W + 12, y + 42, al_map_rgb(200, 200, 220));
    al_draw_filled_circle(x + BOSS_W + 8, y + 52, 13, verde);
    al_draw_circle(x + BOSS_W + 8, y + 52, 13, al_map_rgb(220, 255, 220), 2);
    al_draw_filled_circle(x + BOSS_W + 8, y + 22 + bolha, 3, verde);
    al_draw_filled_circle(x + BOSS_W + 15, y + 12 - bolha, 2, verde);
}

void desenhar_barra_boss() {
    float x1 = 280, x2 = 940, y1 = 10, y2 = 38;
    float cheia = (x2 - x1 - 4) * boss_vida / (float)BOSS_VIDA;
    if (cheia < 0) cheia = 0;

    al_draw_filled_rectangle(x1, y1, x2, y2, al_map_rgb(60, 0, 20));
    al_draw_filled_rectangle(x1 + 2, y1 + 2, x1 + 2 + cheia, y2 - 2, al_map_rgb(190, 40, 200));
    al_draw_rectangle(x1, y1, x2, y2, al_map_rgb(255, 220, 80), 3);
    desenhar_texto("ALQUIMISTA SOMBRIO", (x1 + x2) / 2.0f, 44, 2, al_map_rgb(255, 255, 255), 1);
}

void desenhar_projeteis_boss() {
    int i;
    for (i = 0; i < NUM_PROJ_BOSS; i++) {
        if (!proj_boss[i].ativa) continue;
        al_draw_filled_circle(proj_boss[i].x, proj_boss[i].y, 9, al_map_rgb(150, 50, 200));
        al_draw_filled_circle(proj_boss[i].x, proj_boss[i].y, 4, al_map_rgb(140, 255, 140));
    }
}

void desenhar_pergunta() {
    int i, esc;
    char txt[100];
    Pergunta* q = &perguntas[pergunta_atual];

    al_draw_filled_rectangle(120, 130, 1160, 610, al_map_rgba(10, 8, 20, 240));
    al_draw_rectangle(120, 130, 1160, 610, al_map_rgb(190, 40, 200), 4);
    desenhar_texto("PERGUNTA DO ALQUIMISTA", LARGURA / 2, 150, 3, al_map_rgb(255, 220, 80), 1);

    esc = ((int)strlen(q->enunciado) * 18 <= 980) ? 3 : 2;
    desenhar_texto(q->enunciado, LARGURA / 2, 215, esc, al_map_rgb(255, 255, 255), 1);

    for (i = 0; i < 4; i++) {
        float y0 = 280.0f + i * 70;
        al_draw_filled_rectangle(180, y0, 1100, y0 + 56, al_map_rgba(40, 36, 60, 255));
        al_draw_rectangle(180, y0, 1100, y0 + 56, al_map_rgb(140, 120, 200), 2);
        snprintf(txt, sizeof(txt), "%d - %s", i + 1, q->alt[i]);
        desenhar_texto(txt, 200, y0 + 17, 3, al_map_rgb(140, 210, 255), 0);
    }

    desenhar_texto("O TEMPO FICA PARADO - APERTE 1, 2, 3 OU 4", LARGURA / 2, 575, 2, al_map_rgb(200, 200, 210), 1);
}

void add_movel(Objeto lista[], int* n, Retangulo obst[], int* n_obst, ALLEGRO_BITMAP* img, float x, float y, int plano, int solido) {
    float bw = (float)al_get_bitmap_width(img);
    float bh = (float)al_get_bitmap_height(img);
    float w = bw * 2.0f, h = bh * 2.0f;

    add_obj(lista, n, img, 0, 0, bw, bh, x, y, 2.0f, plano ? -1000.0f : y + h);
    if (solido) {
        add_obst(obst, n_obst, x + 4, y + h * 0.5f, w - 8, h * 0.5f);
    }
}

void desenhar_interior_fundo() {
    int tile = 32, xx, yy;
    int sw = al_get_bitmap_width(img_int_piso);
    int sh = al_get_bitmap_height(img_int_piso);

    al_clear_to_color(al_map_rgb(15, 10, 8));

    for (yy = 120; yy < 600; yy += tile) {
        for (xx = 240; xx < 1040; xx += tile) {
            al_draw_scaled_bitmap(img_int_piso, 0, 0, sw, sh, (float)xx, (float)yy, (float)tile, (float)tile, 0);
        }
    }
    for (xx = 240; xx < 1040; xx += tile) {
        al_draw_scaled_bitmap(img_int_parede_topo, 0, 0, sw, sh, (float)xx, 56, (float)tile, (float)tile, 0);
        al_draw_scaled_bitmap(img_int_parede_base, 0, 0, sw, sh, (float)xx, 56 + (float)tile, (float)tile, (float)tile, 0);
    }
    al_draw_rectangle(240, 56, 1040, 600, al_map_rgb(30, 20, 10), 4);
}

void desenhar_legenda() {
    int i;
    const char* linhas[8] = { "SETAS - ANDAR", "E - ESPADA", "Q - PICARETA", "R - ESCUDO", "T - RAIO",
        "F - FABRICAR (CASA)", "ESC - SAIR", "1 A 4 - RESPONDER (BOSS)" };
    ALLEGRO_COLOR acesa = al_map_rgb(235, 235, 235);
    ALLEGRO_COLOR apagada = al_map_rgb(90, 90, 90);
    float larg = 24 * 12 + 16;
    float x = LARGURA - larg - 6;

    al_draw_filled_rectangle(x, 6, x + larg, 6 + 8 * 18 + 10, al_map_rgba(15, 12, 20, 190));
    for (i = 0; i < 8; i++) {
        ALLEGRO_COLOR cor = acesa;
        if (i == 3 && !fabricada[FERR_ESCUDO]) cor = apagada;
        if (i == 4 && !fabricada[FERR_RAIO]) cor = apagada;
        desenhar_texto(linhas[i], x + 8, 12.0f + i * 18, 2, cor, 0);
    }
}

void desenhar_hud(Jogador* p, int cena) {
    int i;
    char txt[100];
    const char* nomes_curtos[NUM_FERR] = { "ESCUDO (R)", "ESPADA+", "RAIO (T)" };

    al_draw_filled_rectangle(10, 10, 10 + 20 * VIDA_MAX, 26, al_map_rgb(100, 0, 0));
    al_draw_filled_rectangle(10, 10, 10 + 20 * p->vida, 26, al_map_rgb(0, 220, 0));
    al_draw_rectangle(10, 10, 10 + 20 * VIDA_MAX, 26, al_map_rgb(0, 0, 0), 2);

    desenhar_legenda();

    for (i = 0; i < NUM_ELEMENTOS; i++) {
        float x = 10.0f + i * 92, y = ALTURA - 46.0f;
        al_draw_filled_rectangle(x, y, x + 84, y + 36, al_map_rgba(20, 20, 20, 200));
        al_draw_rectangle(x, y, x + 84, y + 36, al_map_rgb(0, 0, 0), 2);
        if (coletados[i] > 0) {
            al_draw_filled_rectangle(x + 6, y + 8, x + 26, y + 28, al_map_rgb(elementos[i].r, elementos[i].g, elementos[i].b));
        }
        snprintf(txt, sizeof(txt), "%s %d", elementos[i].simbolo, coletados[i]);
        desenhar_texto(txt, x + 32, y + 11, 2, al_map_rgb(255, 255, 255), 0);
    }

    for (i = 0; i < NUM_FERR; i++) {
        float x = 10.0f + NUM_ELEMENTOS * 92 + 14 + i * 138, y = ALTURA - 46.0f;
        if (fabricada[i]) {
            al_draw_filled_rectangle(x, y, x + 132, y + 36, al_map_rgba(20, 70, 20, 220));
            al_draw_rectangle(x, y, x + 132, y + 36, al_map_rgb(110, 220, 110), 2);
            desenhar_texto(nomes_curtos[i], x + 8, y + 8, 2, al_map_rgb(110, 220, 110), 0);
        }
        else {
            al_draw_filled_rectangle(x, y, x + 132, y + 36, al_map_rgba(20, 20, 20, 200));
            al_draw_rectangle(x, y, x + 132, y + 36, al_map_rgb(0, 0, 0), 2);
            desenhar_texto(nomes_curtos[i], x + 8, y + 8, 2, al_map_rgb(90, 90, 90), 0);
        }

        if (fabricada[i] && (i == FERR_ESCUDO || i == FERR_RAIO)) {
            float frac = 1.0f;
            ALLEGRO_COLOR cor_rec = al_map_rgb(110, 220, 110);
            if (i == FERR_ESCUDO) {
                if (escudo_ativo > 0) {
                    frac = escudo_ativo / (float)ESCUDO_DURACAO;
                    cor_rec = al_map_rgb(255, 220, 80);
                }
                else if (escudo_recarga > 0) {
                    frac = 1.0f - escudo_recarga / (float)ESCUDO_RECARGA;
                    cor_rec = al_map_rgb(90, 150, 255);
                }
            }
            else if (raio_recarga > 0) {
                frac = 1.0f - raio_recarga / (float)RAIO_RECARGA;
                cor_rec = al_map_rgb(90, 150, 255);
            }
            al_draw_filled_rectangle(x + 4, y + 28, x + 4 + 124 * frac, y + 33, cor_rec);
        }
    }

    if (cena == 0) {
        int f = nivel_max - 1;
        if (f >= 0 && f < NUM_FERR && !fabricada[f] && pode_fabricar(f)) {
            al_draw_filled_rectangle(10, 34, 590, 60, al_map_rgba(20, 20, 20, 200));
            desenhar_texto("DICA: FABRIQUE UMA FERRAMENTA NA FORNALHA DA CASA", 17, 41, 2, al_map_rgb(255, 220, 110), 0);
        }
        return;
    }
    if (cena != 1) return;

    snprintf(txt, sizeof(txt), "NIVEL %d", nivel + 1);
    desenhar_texto(txt, 10 + 20 * VIDA_MAX + 15, 11, 2, al_map_rgb(240, 230, 200), 0);

    if (nivel == NIVEL_BOSS) {
        snprintf(txt, sizeof(txt), "DERROTE O ALQUIMISTA!");
        al_draw_filled_rectangle(10, 34, 10 + strlen(txt) * 12 + 14, 60, al_map_rgba(20, 20, 20, 200));
        desenhar_texto(txt, 17, 41, 2, al_map_rgb(255, 220, 110), 0);
        desenhar_barra_boss();
    }
    else {
        texto_missao(txt, sizeof(txt));
        if (progresso[nivel] >= MISSAO_META) snprintf(txt, sizeof(txt), "MISSAO COMPLETA! FABRIQUE NA CASA OU AVANCE");
        al_draw_filled_rectangle(10, 34, 10 + strlen(txt) * 12 + 14, 60, al_map_rgba(20, 20, 20, 200));
        desenhar_texto(txt, 17, 41, 2, progresso[nivel] >= MISSAO_META ? al_map_rgb(110, 220, 110) : al_map_rgb(255, 255, 255), 0);

        for (i = 0; i < MISSAO_META; i++) {
            float x = 10.0f + i * 24;
            if (i < progresso[nivel]) al_draw_filled_rectangle(x, 66, x + 18, 84, al_map_rgb(110, 220, 110));
            al_draw_rectangle(x, 66, x + 18, 84, al_map_rgb(200, 200, 200), 2);
        }
    }

    if (aviso_t > 0) {
        ALLEGRO_COLOR cor = al_map_rgb(255, 220, 110);
        float l1 = (float)strlen(aviso[0]), l2 = (float)strlen(aviso[1]);
        float larg = (l1 > l2 ? l1 : l2) * 12 + 20;

        if (aviso_tipo == 0) cor = al_map_rgb(115, 230, 115);
        if (aviso_tipo == 1) cor = al_map_rgb(255, 115, 100);

        al_draw_filled_rectangle(10, 92, 10 + larg, 92 + 56, al_map_rgba(15, 12, 20, 220));
        al_draw_rectangle(10, 92, 10 + larg, 92 + 56, cor, 2);
        desenhar_texto(aviso[0], 20, 100, 2, cor, 0);
        desenhar_texto(aviso[1], 20, 124, 2, cor, 0);
    }
}

void desenhar_opcoes(int sel, float y0) {
    int i;
    const char* nomes[2] = { "JOGAR NOVAMENTE", "SAIR" };

    for (i = 0; i < 2; i++) {
        float y = y0 + i * 70;
        ALLEGRO_COLOR cor = (i == sel) ? al_map_rgb(255, 220, 80) : al_map_rgb(255, 255, 255);

        if (i == sel) al_draw_filled_rectangle(LARGURA / 2 - 220, y, LARGURA / 2 + 220, y + 56, al_map_rgb(80, 64, 20));
        al_draw_rectangle(LARGURA / 2 - 220, y, LARGURA / 2 + 220, y + 56, (i == sel) ? al_map_rgb(255, 220, 80) : al_map_rgb(110, 110, 120), 3);
        desenhar_texto(nomes[i], LARGURA / 2, y + 14, 4, cor, 1);
    }
}

void desenhar_tela_morte() {
    Curiosidade* c = &curiosidades[morte_idx];

    al_clear_to_color(al_map_rgb(50, 10, 18));
    desenhar_texto("REACAO FALHOU", LARGURA / 2, 50, 9, al_map_rgb(255, 90, 70), 1);
    desenhar_texto("O EXPERIMENTO DEU ERRADO!", LARGURA / 2, 140, 3, al_map_rgb(255, 255, 255), 1);

    al_draw_filled_rectangle(540, 200, 740, 340, al_map_rgb(30, 10, 30));
    al_draw_rectangle(540, 200, 740, 340, al_map_rgb(255, 200, 80), 4);
    desenhar_texto(c->simbolo, LARGURA / 2, 218, 14, al_map_rgb(255, 220, 80), 1);

    desenhar_texto("CURIOSIDADE:", LARGURA / 2, 370, 3, al_map_rgb(140, 210, 255), 1);
    desenhar_texto(c->texto, LARGURA / 2, 415, 2, al_map_rgb(255, 255, 255), 1);

    desenhar_opcoes(opcao_menu, 480);
    desenhar_texto("SETAS - ESCOLHER   ENTER - CONFIRMAR", LARGURA / 2, 650, 2, al_map_rgb(170, 170, 180), 1);
}

void desenhar_tela_final() {
    int i, n_ferr = 0;
    char txt[100];

    al_clear_to_color(al_map_rgb(20, 30, 80));
    desenhar_texto("JOGO COMPLETO!", LARGURA / 2, 70, 8, al_map_rgb(255, 220, 80), 1);
    desenhar_texto("PARABENS! VOCE DOMINOU OS ELEMENTOS!", LARGURA / 2, 160, 3, al_map_rgb(255, 255, 255), 1);

    for (i = 0; i < NUM_NIVEIS - 1; i++) {
        Elemento* e = &elementos[alvo_nivel[i]];
        snprintf(txt, sizeof(txt), "FASE %d: %s - %s (%d) - %s", i + 1, e->simbolo, e->nome, e->numero, e->uso);
        desenhar_texto(txt, LARGURA / 2, 235 + i * 34, 2, al_map_rgb(140, 210, 255), 1);
    }
    desenhar_texto("FASE 5: ALQUIMISTA SOMBRIO DERROTADO COM QUIMICA!", LARGURA / 2, 235 + (NUM_NIVEIS - 1) * 34, 2, al_map_rgb(220, 150, 255), 1);

    for (i = 0; i < NUM_FERR; i++) n_ferr += fabricada[i];
    snprintf(txt, sizeof(txt), "FERRAMENTAS FABRICADAS: %d DE %d", n_ferr, NUM_FERR);
    desenhar_texto(txt, LARGURA / 2, 430, 3, al_map_rgb(110, 220, 110), 1);

    desenhar_opcoes(opcao_menu, 500);
    desenhar_texto("SETAS - ESCOLHER   ENTER - CONFIRMAR", LARGURA / 2, 650, 2, al_map_rgb(170, 170, 180), 1);
}

int menu(ALLEGRO_DISPLAY* janela) {
    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    ALLEGRO_EVENT ev;
    int resultado = -1;

    al_register_event_source(fila, al_get_keyboard_event_source());
    al_register_event_source(fila, al_get_display_event_source(janela));

    while (resultado == -1) {
        al_set_target_bitmap(tela);
        al_clear_to_color(al_map_rgb(20, 30, 80));
        desenhar_texto("ELEMENTAL ADVENTURE", LARGURA / 2, 150, 6, al_map_rgb(255, 220, 80), 1);
        desenhar_texto("Jogo educativo de Quimica", LARGURA / 2, 220, 3, al_map_rgb(255, 255, 255), 1);
        desenhar_texto("Explore, minere e descubra os elementos!", LARGURA / 2, 290, 2, al_map_rgb(140, 210, 255), 1);
        desenhar_texto("Curiosidade: o ouro (Au) nao enferruja!", LARGURA / 2, 330, 2, al_map_rgb(140, 210, 255), 1);
        desenhar_texto("Na casa, aperte F perto da fornalha para fabricar ferramentas", LARGURA / 2, 370, 2, al_map_rgb(140, 210, 255), 1);
        desenhar_texto("ENTER - Jogar", LARGURA / 2, 450, 4, al_map_rgb(255, 255, 255), 1);
        desenhar_texto("ESC - Sair", LARGURA / 2, 500, 4, al_map_rgb(255, 255, 255), 1);
        desenhar_texto("F11 - Tela cheia / janela", LARGURA / 2, 570, 2, al_map_rgb(170, 170, 180), 1);
        ampliar_tela(janela);

        al_wait_for_event(fila, &ev);
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) resultado = 0;
        if (ev.type == ALLEGRO_EVENT_DISPLAY_RESIZE) al_acknowledge_resize(janela);
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER) resultado = 1;
            if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) resultado = 0;
            if (ev.keyboard.keycode == ALLEGRO_KEY_F11) alternar_tela_cheia(janela);
        }
    }
    al_destroy_event_queue(fila);
    return resultado;
}

int main() {
    if (!al_init()) {
        printf("Erro ao iniciar o Allegro\n");
        return -1;
    }
    al_install_keyboard();
    al_init_primitives_addon();
    al_init_image_addon();
    srand((unsigned)time(NULL));

    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW | ALLEGRO_RESIZABLE);
    ALLEGRO_DISPLAY* janela = al_create_display(LARGURA, ALTURA);
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    ALLEGRO_EVENT ev;
    int i, j;

    if (!janela || !timer || !fila) {
        printf("Erro ao criar janela ou timer\n");
        return -1;
    }
    al_set_window_title(janela, "Elemental Adventure - 16:9");
    al_set_display_flag(janela, ALLEGRO_FULLSCREEN_WINDOW, true);

    int flags_antigas = al_get_new_bitmap_flags();
    al_set_new_bitmap_flags(flags_antigas | ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);
    tela = al_create_bitmap(LARGURA, ALTURA);
    al_set_new_bitmap_flags(flags_antigas);
    if (!tela) {
        printf("Erro ao criar a tela virtual\n");
        return -1;
    }

    static const char* arq_cav[CAV_NUM_IMGS] = {
        CAV_PASTA "128/Beige_rpck_dark_shadow1.png",
        CAV_PASTA "64/Beige_rpck_dark_shadow2.png",
        CAV_PASTA "64/Beige_rpck_dark_shadow3.png",
        CAV_PASTA "64/Blue-green_crystal_dark_shadow1.png",
        CAV_PASTA "32/Blue-green_crystal_dark_shadow3.png",
        CAV_PASTA "64/mushroom1_dark_shadow1.png",
        CAV_PASTA "64/Bonefire_dark_shadow.png",
        CAV_PASTA "32/Human_skeleton_dark_shadow.png"
    };
    int imagens_ok = 1;

    img_player = carregar("Assets/Player.png");
    img_player_acoes = carregar("Assets/Player_Actions.png");
    img_slime = carregar("Assets/Slime_Green.png");
    img_esq = carregar("Assets/Skeleton_Archer.png");
    img_grama = carregar("Assets/Grass_Middle.png");
    img_caminho = carregar("Assets/Path_Tile.png");
    img_agua = carregar("Assets/Water_Tile.png");
    img_decor = carregar("Assets/Outdoor_Decor_Free.png");
    img_casa = carregar("Assets/House_1_Wood_Base_Blue.png");
    img_arvore = carregar("Assets/Oak_Tree.png");
    img_arvore_peq = carregar("Assets/Oak_Tree_Small.png");
    img_bau = carregar("Assets/Chest.png");
    img_int_piso = carregar("Assets/Interior_Floor.png");
    img_int_parede_topo = carregar("Assets/Interior_Wall_Top.png");
    img_int_parede_base = carregar("Assets/Interior_Wall_Base.png");
    img_int_capacho = carregar("Assets/Interior_Door_Mat.png");
    img_int_cama = carregar("Assets/Interior_Bed.png");
    img_int_mesa = carregar("Assets/Interior_Table.png");
    img_int_escrivaninha = carregar("Assets/Interior_Desk.png");
    img_int_tapete = carregar("Assets/Interior_Rug.png");
    img_int_fornalha = carregar("Assets/Interior_Furnace.png");
    img_int_estante = carregar("Assets/Interior_Bookshelf.png");
    img_int_janela = carregar("Assets/Interior_Window.png");
    img_int_bau = carregar("Assets/Interior_Chest.png");
    for (i = 0; i < CAV_NUM_IMGS; i++) {
        img_cav[i] = carregar(arq_cav[i]);
        if (!img_cav[i]) imagens_ok = 0;
    }

    if (!img_player || !img_player_acoes || !img_slime || !img_grama || !img_caminho || !img_agua ||
        !img_decor || !img_casa || !img_arvore || !img_arvore_peq || !img_bau ||
        !img_int_piso || !img_int_parede_topo || !img_int_parede_base || !img_int_capacho ||
        !img_int_cama || !img_int_mesa || !img_int_escrivaninha || !img_int_tapete ||
        !img_int_fornalha || !img_int_estante || !img_int_janela || !img_int_bau || !imagens_ok) {
        printf("Verifique se as pastas Assets e assets_cave estao na pasta do projeto.\n");
        return -1;
    }

    if (menu(janela) == 0) return 0;

    al_register_event_source(fila, al_get_display_event_source(janela));
    al_register_event_source(fila, al_get_keyboard_event_source());
    al_register_event_source(fila, al_get_timer_event_source(timer));

    Jogador p = { 600, 450, 36, 62, 5, VIDA_MAX, 0, 0, 0, 0, 0, 0, 0 };

    int cena = 0;

    Retangulo obst_mapa[MAX_OBST], obst_cav[MAX_OBST], obst_casa[MAX_OBST];
    Objeto obj_mapa[MAX_OBJ], obj_cav[MAX_OBJ], obj_casa[MAX_OBJ];
    int n_obst_mapa = 0, n_obst_cav = 0, n_obst_casa = 0;
    int n_obj_mapa = 0, n_obj_cav = 0, n_obj_casa = 0;

    float casa_x = 40, casa_y = 60;
    float casa_h = al_get_bitmap_height(img_casa) * 3.0f;
    float base_casa = casa_y + casa_h - 10;
    Retangulo parede_casa = { casa_x + 40, base_casa - 369, 210, 335 };
    float linha_chao = parede_casa.y + parede_casa.h;
    Retangulo porta_casa = { casa_x + 100, linha_chao - 26, 48, 14 };

    add_obst(obst_mapa, &n_obst_mapa, parede_casa.x, parede_casa.y, porta_casa.x - parede_casa.x, parede_casa.h);
    add_obst(obst_mapa, &n_obst_mapa, porta_casa.x + porta_casa.w, parede_casa.y,
        (parede_casa.x + parede_casa.w) - (porta_casa.x + porta_casa.w), parede_casa.h);
    add_obj(obj_mapa, &n_obj_mapa, img_casa, 0, 0, (float)al_get_bitmap_width(img_casa), (float)al_get_bitmap_height(img_casa),
        casa_x, casa_y, 3, porta_casa.y);

    add_obst(obst_mapa, &n_obst_mapa, LAGO_X + 18, LAGO_Y + 20, LAGO_COLS * TILE - 38, LAGO_LINHAS * TILE - 42);

    float arv[4][2] = { { 0, 0 },{ 1100, 20 },{ 1140, 540 },{ 20, 560 } };
    for (i = 0; i < 4; i++) {
        add_obst(obst_mapa, &n_obst_mapa, arv[i][0] + 52, arv[i][1] + 108, 24, 20);
        add_obj(obj_mapa, &n_obj_mapa, img_arvore, 0, 0, (float)al_get_bitmap_width(img_arvore), (float)al_get_bitmap_height(img_arvore),
            arv[i][0], arv[i][1], 2, arv[i][1] + 128);
    }

    float arv_p[3][2] = { { 300, 100 },{ 500, 150 },{ 1000, 560 } };
    for (i = 0; i < 3; i++) {
        float base = (i % 2) ? 87.0f : 96.0f;
        add_obst(obst_mapa, &n_obst_mapa, arv_p[i][0] + 33, arv_p[i][1] + base - 18, 18, 18);
        add_obj(obj_mapa, &n_obj_mapa, img_arvore_peq, (float)(34 + (i % 2) * 32), 0, 28, 48,
            arv_p[i][0], arv_p[i][1], 3, arv_p[i][1] + base);
    }

    add_obj(obj_mapa, &n_obj_mapa, img_decor, 68, 72, 10, 40, POSTE_ESQ_X, POSTE_Y, 3, POSTE_Y + 117);
    add_obj(obj_mapa, &n_obj_mapa, img_decor, 68, 72, 10, 40, POSTE_DIR_X, POSTE_Y, 3, POSTE_Y + 117);
    add_obst(obst_mapa, &n_obst_mapa, POSTE_ESQ_X, POSTE_Y + 96, 27, 21);
    add_obst(obst_mapa, &n_obst_mapa, POSTE_DIR_X, POSTE_Y + 96, 27, 21);
    add_obj(obj_mapa, &n_obj_mapa, img_bau, 0, 0, 16, 16, BAU_X, BAU_Y, 2, BAU_Y + 32);
    add_obst(obst_mapa, &n_obst_mapa, BAU_X, BAU_Y + 12, 32, 20);

    add_obst(obst_cav, &n_obst_cav, 0, 0, LARGURA, 200);
    add_obst(obst_cav, &n_obst_cav, 0, 630, LARGURA, 90);
    add_obst(obst_cav, &n_obst_cav, 0, 200, 40, 100);
    add_obst(obst_cav, &n_obst_cav, 0, 480, 40, 150);
    add_obst(obst_cav, &n_obst_cav, 1240, 200, 40, 430);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_ROCHA_M, 330, 262, 1.5f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_CRISTAL_M, 600, 255, 1.5f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_ROCHA_G, 930, 268, 1.0f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_COGUMELO, 1150, 275, 1.5f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_CRISTAL_P, 240, 585, 2.0f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_ROCHA_P, 560, 590, 1.5f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_COGUMELO, 800, 585, 1.5f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_CRISTAL_M, 1060, 580, 1.5f, 1);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_ESQUELETO, 420, 440, 2.0f, 0);
    add_decor_cav(obj_cav, &n_obj_cav, obst_cav, &n_obst_cav, CAV_FOGUEIRA, 220, 300, 1.5f, 0);

    add_obst(obst_casa, &n_obst_casa, 0, 0, 240, ALTURA);
    add_obst(obst_casa, &n_obst_casa, 1040, 0, 240, ALTURA);
    add_obst(obst_casa, &n_obst_casa, 0, 0, LARGURA, 120);
    add_obst(obst_casa, &n_obst_casa, 0, 600, LARGURA, 120);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_tapete, 590, 330, 1, 0);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_capacho, 608, 568, 1, 0);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_janela, 560, 62, 1, 0);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_janela, 860, 62, 1, 0);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_cama, 264, 106, 0, 1);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_estante, 400, 90, 0, 1);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_fornalha, 930, 60, 0, 1);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_escrivaninha, 280, 330, 0, 1);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_mesa, 612, 340, 0, 1);
    add_movel(obj_casa, &n_obj_casa, obst_casa, &n_obst_casa, img_int_bau, 975, 330, 0, 1);

    Retangulo portal = { 0, CAMINHO_Y, 40, 3 * TILE };
    Retangulo saida = { 0, 300, 70, 180 };
    Retangulo proximo = { 1170, 300, 70, 180 };
    Retangulo porta_int = { 608, 572, 64, 28 };

    int sair = 0;
    int soltar = 0;

    for (i = 0; i < NUM_NIVEIS; i++) { progresso[i] = 0; erros[i] = 0; }
    for (i = 0; i < NUM_ELEMENTOS; i++) coletados[i] = 0;
    for (i = 0; i < NUM_FERR; i++) fabricada[i] = 0;
    msg_craft[0] = '\0';
    resetar_nivel();
    al_start_timer(timer);

    while (!sair) {
        al_wait_for_event(fila, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) sair = 1;
        if (ev.type == ALLEGRO_EVENT_DISPLAY_RESIZE) al_acknowledge_resize(janela);

        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            int k = ev.keyboard.keycode;

            if (k == ALLEGRO_KEY_F11) {
                alternar_tela_cheia(janela);
            }
            else if (k == ALLEGRO_KEY_ESCAPE) {
                if (menu_craft) menu_craft = 0;
                else sair = 1;
            }
            else if (fim_jogo || morto) {
                if (k == ALLEGRO_KEY_UP || k == ALLEGRO_KEY_DOWN) opcao_menu = 1 - opcao_menu;
                if (k == ALLEGRO_KEY_ENTER) {
                    if (opcao_menu == 1) {
                        sair = 1;
                    }
                    else if (fim_jogo) {
                        reiniciar_jogo_completo(&p);
                        cena = 0;
                    }
                    else {
                        reiniciar_apos_morte(&p);
                        cena = 0;
                    }
                }
            }
            else if (menu_craft) {
                if (k == ALLEGRO_KEY_F) menu_craft = 0;
                if (k >= ALLEGRO_KEY_1 && k < ALLEGRO_KEY_1 + NUM_FERR) fabricar(k - ALLEGRO_KEY_1);
            }
            else if (cena == 1 && nivel == NIVEL_BOSS && pergunta_aberta) {
                if (k >= ALLEGRO_KEY_1 && k <= ALLEGRO_KEY_4) responder_pergunta(k - ALLEGRO_KEY_1, &p);
            }
            else {
                if (k == ALLEGRO_KEY_F && cena == 2 && perto_fornalha(&p)) {
                    menu_craft = 1;
                    msg_craft[0] = '\0';
                }

                if (k == ALLEGRO_KEY_R) usar_escudo();
                if (k == ALLEGRO_KEY_T && cena == 1) usar_raio(&p);

                if ((k == ALLEGRO_KEY_E || k == ALLEGRO_KEY_Q) && p.tempo_ataque == 0) {
                    p.ferramenta = (k == ALLEGRO_KEY_Q) ? 1 : 0;
                    Retangulo g = area_golpe(&p);
                    p.tempo_ataque = 16;

                    if (cena == 1) {
                        if (p.ferramenta == 0) {
                            golpear_inimigos(g, dano_espada());
                        }
                        else {
                            for (i = 0; i < NUM_VEIOS; i++) {
                                if (minerios[i].ativo && colide(g.x, g.y, g.w, g.h, minerios[i].x, minerios[i].y, TAM_VEIO, TAM_VEIO)) {
                                    minerios[i].vida--;
                                    if (minerios[i].vida <= 0) coletar(&minerios[i], &p);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (ev.type == ALLEGRO_EVENT_TIMER) {
            al_set_target_bitmap(tela);

            if (fim_jogo) {
                desenhar_tela_final();
                ampliar_tela(janela);
                continue;
            }
            if (morto) {
                desenhar_tela_morte();
                ampliar_tela(janela);
                continue;
            }

            ALLEGRO_KEYBOARD_STATE teclado;
            al_get_keyboard_state(&teclado);

            int congelado = (cena == 1 && nivel == NIVEL_BOSS && pergunta_aberta);

            float nx = p.x, ny = p.y;
            int andando = 0;

            if (!al_key_down(&teclado, ALLEGRO_KEY_UP) && !al_key_down(&teclado, ALLEGRO_KEY_DOWN) &&
                !al_key_down(&teclado, ALLEGRO_KEY_LEFT) && !al_key_down(&teclado, ALLEGRO_KEY_RIGHT)) {
                soltar = 0;
            }

            if (p.tempo_ataque == 0 && !menu_craft && !congelado && !soltar) {
                if (al_key_down(&teclado, ALLEGRO_KEY_UP)) { ny -= p.vel; p.dir = 2; p.linha = 5; andando = 1; }
                else if (al_key_down(&teclado, ALLEGRO_KEY_DOWN)) { ny += p.vel; p.dir = 0; p.linha = 3; andando = 1; }
                else if (al_key_down(&teclado, ALLEGRO_KEY_RIGHT)) { nx += p.vel; p.dir = 1; p.linha = 4; andando = 1; }
                else if (al_key_down(&teclado, ALLEGRO_KEY_LEFT)) { nx -= p.vel; p.dir = 3; p.linha = 4; andando = 1; }
            }

            if (nx < 0) nx = 0;
            if (nx + p.w > LARGURA) nx = (float)(LARGURA - p.w);
            if (ny < 0) ny = 0;
            if (ny + p.h > ALTURA) ny = (float)(ALTURA - p.h);

            Retangulo* obst = obst_mapa;
            int n_obst = n_obst_mapa;
            int usa_minerios = 0;
            if (cena == 1) { obst = obst_cav;  n_obst = n_obst_cav;  usa_minerios = 1; }
            if (cena == 2) { obst = obst_casa; n_obst = n_obst_casa; }

            if (!bateu(nx, p.y + p.h - 10, p.w, 10, obst, n_obst, minerios, usa_minerios)) p.x = nx;
            if (!bateu(p.x, ny + p.h - 10, p.w, 10, obst, n_obst, minerios, usa_minerios)) p.y = ny;

            if (andando) {
                p.contador_anim++;
                if (p.contador_anim >= 8) {
                    p.coluna = (p.coluna + 1) % 6;
                    p.contador_anim = 0;
                }
            }

            if (cena == 0) {
                if (colide_pes(&p, portal)) {
                    cena = 1;
                    if (nivel != nivel_max) {
                        nivel = nivel_max;
                        resetar_nivel();
                        aviso_t = 0;
                    }
                    p.x = 100;
                    p.y = 330;
                    p.dir = 1;
                    desencalhar(&p, obst_cav, n_obst_cav);
                    soltar = 1;
                }
                else if (colide_pes(&p, porta_casa)) {
                    cena = 2;
                    p.x = 640 - p.w / 2;
                    p.y = 470;
                    p.dir = 2;
                    soltar = 1;
                }
            }
            else if (cena == 1) {
                if (colide_pes(&p, saida)) {
                    if (nivel > 0) {
                        nivel--;
                        resetar_nivel();
                        aviso_t = 0;
                        p.x = 1090;
                        p.y = 330;
                        p.dir = 3;
                        pergunta_aberta = 0;
                        desencalhar(&p, obst_cav, n_obst_cav);
                        soltar = 1;
                    }
                    else {
                        cena = 0;
                        p.x = 60;
                        p.y = CAMINHO_Y + 40;
                        p.dir = 1;
                        limpar_flechas();
                        soltar = 1;
                    }
                }
                else if (nivel < NUM_NIVEIS - 1 && colide_pes(&p, proximo)) {
                    if (progresso[nivel] >= MISSAO_META) {
                        nivel++;
                        if (nivel > nivel_max) nivel_max = nivel;
                        resetar_nivel();
                        aviso_t = 0;
                        p.x = 100;
                        p.y = 330;
                        p.dir = 1;
                        desencalhar(&p, obst_cav, n_obst_cav);
                        soltar = 1;
                    }
                    else if (aviso_t == 0) {
                        avisar(2, 120, "A PLACA ESTA TRANCADA", "COMPLETE A MISSAO!");
                    }
                }
            }
            else {
                if (colide_pes(&p, porta_int)) {
                    cena = 0;
                    p.x = porta_casa.x + porta_casa.w / 2 - p.w / 2;
                    p.y = linha_chao - 48;
                    p.dir = 0;
                    menu_craft = 0;
                }
            }

            if (cena == 1 && !congelado) {
                for (i = 0; i < NUM_SLIMES; i++) {
                    if (slimes[i].vida <= 0) continue;
                    atualizar_slime(&slimes[i], &p, obst_cav, n_obst_cav, minerios);

                    if (p.invulneravel == 0 && colide(p.x, p.y, p.w, p.h, slimes[i].x, slimes[i].y, SLIME_W, SLIME_H)) {
                        levar_dano(&p, 1);
                    }
                }

                for (i = 0; i < NUM_ESQ; i++) {
                    atualizar_esqueleto(&esqueletos[i], &p, obst_cav, n_obst_cav, minerios, flechas);
                }

                for (i = 0; i < NUM_MORCEGOS; i++) {
                    if (morcegos[i].vida <= 0) continue;
                    atualizar_morcego(&morcegos[i], &p);

                    if (p.invulneravel == 0 && colide(p.x, p.y, p.w, p.h, morcegos[i].x, morcegos[i].y, MORCEGO_W, MORCEGO_H)) {
                        levar_dano(&p, 1);
                        morcegos[i].recuo = 45;
                    }
                }

                for (i = 0; i < NUM_GOLEMS; i++) {
                    if (golens[i].vida <= 0) continue;
                    atualizar_golem(&golens[i], &p, obst_cav, n_obst_cav, minerios);

                    if (p.invulneravel == 0 && colide(p.x, p.y, p.w, p.h, golens[i].x, golens[i].y, GOLEM_W, GOLEM_H)) {
                        levar_dano(&p, 1);
                    }
                }

                if (nivel == NIVEL_BOSS) atualizar_boss(&p, obst_cav, n_obst_cav);

                for (i = 0; i < NUM_FLECHAS; i++) {
                    if (!flechas[i].ativa) continue;
                    flechas[i].x += flechas[i].vx;
                    flechas[i].y += flechas[i].vy;

                    if (flechas[i].x < 0 || flechas[i].x > LARGURA || flechas[i].y < 0 || flechas[i].y > ALTURA) {
                        flechas[i].ativa = 0;
                    }
                    else if (bateu(flechas[i].x - 3, flechas[i].y - 3, 6, 6, obst_cav, n_obst_cav, minerios, 1)) {
                        flechas[i].ativa = 0;
                    }
                    else if (flechas[i].refletida) {
                        for (j = 0; j < NUM_ESQ; j++) {
                            if (esqueletos[j].vida > 0 && colide(flechas[i].x - 3, flechas[i].y - 3, 6, 6,
                                esqueletos[j].x, esqueletos[j].y, ESQ_W, ESQ_H)) {
                                esqueletos[j].vida -= DANO_REFLEXO;
                                esqueletos[j].dano = 12;
                                flechas[i].ativa = 0;
                                break;
                            }
                        }
                    }
                    else if (escudo_acerta(&p, &flechas[i])) {
                        refletir_flecha(&flechas[i]);
                        escudo_brilho = 10;
                    }
                    else if (colide(flechas[i].x - 3, flechas[i].y - 3, 6, 6, p.x, p.y, p.w, p.h)) {
                        if (p.invulneravel == 0) levar_dano(&p, 1);
                        flechas[i].ativa = 0;
                    }
                }
            }

            if (!congelado) {
                if (p.invulneravel > 0) p.invulneravel--;
                if (p.tempo_ataque > 0) p.tempo_ataque--;
                if (escudo_brilho > 0) escudo_brilho--;
                atualizar_ferramentas();
            }
            if (aviso_t > 0) aviso_t--;

            if (p.vida <= 0 && !morto) {
                morto = 1;
                opcao_menu = 0;
                pergunta_aberta = 0;
                morte_idx = rand() % NUM_CURIOSIDADES;
            }

            if (!morto && cena == 1 && nivel == NIVEL_BOSS && boss_vida <= 0) {
                fim_jogo = 1;
                opcao_menu = 0;
            }

            float pes_y = p.y + p.h;

            if (cena == 0) {
                desenhar_chao_mapa();
                desenhar_placa(portal, 0);
                desenhar_objetos(obj_mapa, n_obj_mapa, pes_y, 0);
            }
            else if (cena == 1) {
                desenhar_fundo_caverna(obst_cav);
                desenhar_placa(saida, 0);
                if (nivel < NUM_NIVEIS - 1) {
                    desenhar_placa(proximo, 1);
                    if (progresso[nivel] < MISSAO_META) {
                        float cx = proximo.x + proximo.w / 2.0f;
                        float pe = proximo.y + proximo.h / 2.0f + 24.0f;
                        al_draw_line(cx - 14, pe - 48, cx + 14, pe - 28, al_map_rgb(220, 40, 40), 4);
                        al_draw_line(cx + 14, pe - 48, cx - 14, pe - 28, al_map_rgb(220, 40, 40), 4);
                    }
                }
                desenhar_objetos(obj_cav, n_obj_cav, pes_y, 0);

                for (i = 0; i < NUM_VEIOS; i++) {
                    if (minerios[i].ativo) desenhar_veio(&minerios[i]);
                }
                for (i = 0; i < NUM_SLIMES; i++) {
                    if (slimes[i].vida > 0) desenhar_slime(&slimes[i]);
                }
                for (i = 0; i < NUM_ESQ; i++) {
                    if (esqueletos[i].vida > 0) desenhar_esqueleto(&esqueletos[i]);
                }
                for (i = 0; i < NUM_GOLEMS; i++) {
                    if (golens[i].vida > 0) desenhar_golem(&golens[i]);
                }
                if (nivel == NIVEL_BOSS && boss_vida > 0) desenhar_boss();
            }
            else {
                desenhar_interior_fundo();
                desenhar_objetos(obj_casa, n_obj_casa, pes_y, 0);
            }

            desenhar_jogador(&p);
            desenhar_equipamentos(&p);

            if (cena == 0) desenhar_objetos(obj_mapa, n_obj_mapa, pes_y, 1);
            else if (cena == 1) desenhar_objetos(obj_cav, n_obj_cav, pes_y, 1);
            else desenhar_objetos(obj_casa, n_obj_casa, pes_y, 1);

            if (cena == 1) {
                for (i = 0; i < NUM_MORCEGOS; i++) {
                    if (morcegos[i].vida > 0) desenhar_morcego(&morcegos[i]);
                }
                for (i = 0; i < NUM_FLECHAS; i++) {
                    if (!flechas[i].ativa) continue;
                    ALLEGRO_COLOR cor_flecha = flechas[i].refletida ? al_map_rgb(140, 210, 255) : al_map_rgb(220, 200, 160);
                    al_draw_line(flechas[i].x, flechas[i].y, flechas[i].x - flechas[i].vx * 3, flechas[i].y - flechas[i].vy * 3,
                        cor_flecha, 3);
                    al_draw_filled_circle(flechas[i].x, flechas[i].y, 3, al_map_rgb(255, 255, 255));
                }
                desenhar_projeteis_boss();
                desenhar_raio();
            }

            desenhar_hud(&p, cena);

            if (cena == 2 && !menu_craft && perto_fornalha(&p)) {
                desenhar_texto("APERTE F PARA FABRICAR", LARGURA / 2, 540, 3, al_map_rgb(255, 220, 110), 1);
            }
            if (menu_craft) desenhar_menu_craft();

            if (cena == 1 && nivel == NIVEL_BOSS && pergunta_aberta) desenhar_pergunta();

            ampliar_tela(janela);
        }
    }

    al_destroy_bitmap(tela);
    al_destroy_bitmap(img_player);
    al_destroy_bitmap(img_player_acoes);
    al_destroy_bitmap(img_slime);
    al_destroy_bitmap(img_esq);
    al_destroy_bitmap(img_grama);
    al_destroy_bitmap(img_caminho);
    al_destroy_bitmap(img_agua);
    al_destroy_bitmap(img_decor);
    al_destroy_bitmap(img_casa);
    al_destroy_bitmap(img_arvore);
    al_destroy_bitmap(img_arvore_peq);
    al_destroy_bitmap(img_bau);
    al_destroy_bitmap(img_int_piso);
    al_destroy_bitmap(img_int_parede_topo);
    al_destroy_bitmap(img_int_parede_base);
    al_destroy_bitmap(img_int_capacho);
    al_destroy_bitmap(img_int_cama);
    al_destroy_bitmap(img_int_mesa);
    al_destroy_bitmap(img_int_escrivaninha);
    al_destroy_bitmap(img_int_tapete);
    al_destroy_bitmap(img_int_fornalha);
    al_destroy_bitmap(img_int_estante);
    al_destroy_bitmap(img_int_janela);
    al_destroy_bitmap(img_int_bau);
    for (i = 0; i < CAV_NUM_IMGS; i++) al_destroy_bitmap(img_cav[i]);

    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    al_destroy_display(janela);
    return 0;
}
