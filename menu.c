#include "jogo.h"

/* ---------------- MENUS ---------------- */
int menu_principal(void) {
    int op;
    do {
        printf("\n=== MENU PRINCIPAL ===\n1 - Iniciar novo jogo\n2 - Continuar\n");
        printf("3 - Anotacoes\n4 - Fichas dos personagens\nEscolha: ");
        op = ler_numero();
    } while (op < 1 || op > 4);
    return op;
}

void novo_jogo(Jogo *j) {
    int i;
    printf("Digite seu nome, caçador de bruxas: ");
    ler_linha(j->nome, 50);
    if (j->nome[0] == '\0') strcpy(j->nome, "Caçador");
    j->dia = 1;
    for (i = 0; i < PERSONAGENS; i++) j->entrevistas[i] = 0;
    remove("save.txt");                               /* apaga o jogo anterior */
    remove("fichas.txt");
    remove("anotacoes.txt");
    salvar_jogo(j);
    printf("\nBem-vindo, %s! Voce tem %d dias para descobrir quem é a bruxa.\n", j->nome, DIA_FINAL);
}

int jogar_dia(Jogo *j) {                              /* devolve 1 quando o jogo termina */
    anunciar_dia(j->dia);
    if (j->dia < DIA_FINAL) {
        investigar_dia(j);
        fazer_anotacao(j->dia);
        j->dia++;
        salvar_jogo(j);
        printf("\n(progresso salvo)\n");
        return 0;
    }
    ultimo_dia(j);
    remove("save.txt");                               /* fichas e anotacoes continuam salvas */
    return 1;
}