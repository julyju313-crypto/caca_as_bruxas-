#ifndef JOGO_H
#define JOGO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PERSONAGENS 5      /* quantidade de personagens */
#define DIA_FINAL   5      /* no dia 5 o jogador acusa a bruxa */
#define DIAS        4      /* dias de investigacao */
#define POR_DIA     2      /* entrevistas por dia */

/* ---------------- STRUCTS ---------------- */
typedef struct {
    const char *nome;
    int idade;
    const char *contexto;
    const char *ocupacao;
    const char *acusacao;
} Personagem;

typedef struct {
    char nome[50];
    int dia;                       /* proximo dia a jogar */
    int entrevistas[PERSONAGENS];  /* quantas vezes entrevistou cada personagem */
} Jogo;

/* ---------------- DADOS (definidos em personagens.c) ---------------- */
extern Personagem personagens[PERSONAGENS];
extern const char *perguntas[PERSONAGENS][DIAS][2];
extern const char *respostas[PERSONAGENS][DIAS][2];
extern const char *intro_dia[DIA_FINAL];

/* ---------------- FUNCOES ---------------- */
/* funcoes.c */
void ler_linha(char *texto, int tamanho);
int ler_numero(void);
void minusculas(char *texto);
void salvar_jogo(Jogo *j);
int carregar_jogo(Jogo *j);
void mostrar_arquivo(char *arquivo, char *mensagem_vazio);
void anunciar_dia(int dia);
void mostrar_vila(Jogo *j);
void dialogo(int p, int dia);
void investigar_dia(Jogo *j);
void ultimo_dia(Jogo *j);

/* personagens.c */
void mostrar_ficha(int p);
void guardar_ficha(int p);
void buscar_ficha(void);
void menu_fichas(void);

/* anotacoes.c */
void fazer_anotacao(int dia);
void menu_anotacoes(void);

/* menu.c */
int menu_principal(void);
void novo_jogo(Jogo *j);
int jogar_dia(Jogo *j);

#endif