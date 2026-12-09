#include "jogo.h"

/* ---------------- ANOTACOES ---------------- */
void fazer_anotacao(int dia) {                        /* pede um texto e grava em anotacoes.txt */
    char texto[200];
    FILE *f;
    printf("\nAnotacao sobre a sua suspeita:\n> ");
    ler_linha(texto, 200);
    if (texto[0] == '\0') { printf("Nenhuma anotacao registrada.\n"); return; }
    f = fopen("anotacoes.txt", "a");
    if (f == NULL) { printf("Nao foi possivel salvar a anotacao.\n"); return; }
    fprintf(f, "Fim do dia %d: %s\n", dia, texto);
    fclose(f);
}

void menu_anotacoes(void) {
    int op;
    Jogo j;
    do {
        printf("\n=== ANOTACOES ===\n1 - Ler minhas anotacoes\n2 - Escrever nova anotacao\n0 - Voltar\nEscolha: ");
        op = ler_numero();
        if (op == 1) {
            mostrar_arquivo("anotacoes.txt", "Voce ainda nao fez nenhuma anotacao.");
        } else if (op == 2) {
            if (carregar_jogo(&j) == 0 || j.dia < 2)
                printf("\nVoce so pode anotar depois do primeiro dia de investigacao.\n");
            else
                fazer_anotacao(j.dia - 1);
        } else if (op != 0) {
            printf("Opcao invalida.\n");
        }
    } while (op != 0);
}