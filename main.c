#include "jogo.h"

/* ---------------- MAIN ---------------- */
int main(void) {
    Jogo jogo;
    int op, fim = 0;

    while (fim == 0) {
        op = menu_principal();
        if (op == 1) {
            novo_jogo(&jogo);
            fim = jogar_dia(&jogo);
        } else if (op == 2) {
            if (carregar_jogo(&jogo) == 1) {
                printf("\nBem-vindo de volta, %s!\n", jogo.nome);
                fim = jogar_dia(&jogo);
            } else {
                printf("\nNenhum jogo salvo encontrado. Inicie um novo jogo.\n");
            }
        } else if (op == 3) {
            menu_anotacoes();
        } else {
            menu_fichas();
        }
    }
    return 0;
}