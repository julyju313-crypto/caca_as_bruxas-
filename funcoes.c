#include "jogo.h"

/* ---------------- FUNCOES BASICAS ---------------- */
void ler_linha(char *texto, int tamanho) {            /* le uma linha do teclado */
    if (fgets(texto, tamanho, stdin) == NULL) { printf("\n"); exit(0); }
    texto[strcspn(texto, "\n")] = '\0';
}

int ler_numero(void) {                                /* le um numero; se nao for numero, devolve -1 */
    char texto[50];
    ler_linha(texto, 50);
    if (isdigit((unsigned char)texto[0])) return atoi(texto);
    return -1;
}

void minusculas(char *texto) {                        /* deixa a string em letras minusculas */
    int i;
    for (i = 0; texto[i] != '\0'; i++)
        texto[i] = tolower((unsigned char)texto[i]);
}

/* ---------------- ARQUIVOS ---------------- */
void salvar_jogo(Jogo *j) {
    int i;
    FILE *f = fopen("save.txt", "w");
    if (f == NULL) { printf("Nao foi possivel salvar o jogo.\n"); return; }
    fprintf(f, "%s\n%d\n", j->nome, j->dia);
    for (i = 0; i < PERSONAGENS; i++)
        fprintf(f, "%d ", j->entrevistas[i]);
    fprintf(f, "\n");
    fclose(f);
}

int carregar_jogo(Jogo *j) {                          /* devolve 1 se achou o save, 0 se nao */
    int i;
    FILE *f = fopen("save.txt", "r");
    if (f == NULL) return 0;
    if (fgets(j->nome, 50, f) == NULL || fscanf(f, "%d", &j->dia) != 1 || j->dia < 1 || j->dia > DIA_FINAL) {
        fclose(f);
        return 0;
    }
    j->nome[strcspn(j->nome, "\n")] = '\0';
    for (i = 0; i < PERSONAGENS; i++)
        if (fscanf(f, "%d", &j->entrevistas[i]) != 1) j->entrevistas[i] = 0;
    fclose(f);
    return 1;
}

void mostrar_arquivo(char *arquivo, char *mensagem_vazio) {   /* mostra o conteudo de um arquivo */
    char linha[600];
    int tem = 0;
    FILE *f = fopen(arquivo, "r");
    if (f != NULL) {
        printf("\n");
        while (fgets(linha, 600, f) != NULL) {
            printf("%s", linha);
            tem = 1;
        }
        fclose(f);
    }
    if (tem == 0) printf("\n%s\n", mensagem_vazio);
}

/* ---------------- TELAS DO JOGO ---------------- */
void anunciar_dia(int dia) {
    printf("\n\n==================================================\n");
    printf("                  A M A N H E C E U\n");
    printf("                    DIA %d DE %d\n", dia, DIA_FINAL);
    printf("==================================================\n");
    printf("\n%s\n", intro_dia[dia - 1]);
}

void mostrar_vila(Jogo *j) {
    int i;
    printf("\n=== Vila Paranapiacaba ===\n");
    for (i = 0; i < PERSONAGENS; i++) {
        printf("%d - %-12s", i + 1, personagens[i].nome);
        if (j->entrevistas[i] > 0) printf("[entrevistado]");
        printf("\n");
    }
}

void dialogo(int p, int dia) {                        /* o jogador faz as perguntas A e B, em qualquer ordem */
    int fezA = 0, fezB = 0;
    char letra[50];
    while (fezA == 0 || fezB == 0) {
        printf("\n");
        if (fezA == 0) printf("A- %s\n", perguntas[p][dia - 1][0]);
        if (fezB == 0) printf("B- %s\n", perguntas[p][dia - 1][1]);
        if (fezA == 0 && fezB == 0) printf("Escolha A ou B: ");
        else if (fezA == 1) printf("Escolha B: ");
        else printf("Escolha A: ");
        ler_linha(letra, 50);
        minusculas(letra);
        if (letra[0] == 'a' && fezA == 0) {
            printf("\n%s: %s\n", personagens[p].nome, respostas[p][dia - 1][0]);
            fezA = 1;
        } else if (letra[0] == 'b' && fezB == 0) {
            printf("\n%s: %s\n", personagens[p].nome, respostas[p][dia - 1][1]);
            fezB = 1;
        } else if (letra[0] == 'a' || letra[0] == 'b') {
            printf("Voce ja fez essa pergunta.\n");
        } else {
            printf("Opcao invalida.\n");
        }
    }
}

void investigar_dia(Jogo *j) {                        /* 2 entrevistas por dia, sem repetir o personagem */
    int feitas = 0, hoje[PERSONAGENS] = {0}, e;
    while (feitas < POR_DIA) {
        mostrar_vila(j);
        printf("\nEntrevistas de hoje: %d/%d\n", feitas, POR_DIA);
        printf("Quem voce ira investigar? ");
        e = ler_numero() - 1;
        if (e < 0 || e >= PERSONAGENS) {
            printf("Personagem invalido.\n");
        } else if (hoje[e] == 1) {
            printf("Voce ja interrogou %s hoje.\n", personagens[e].nome);
        } else {
            hoje[e] = 1;
            if (j->entrevistas[e] == 0) {             /* a ficha aparece so na primeira vez */
                mostrar_ficha(e);
                guardar_ficha(e);
            }
            dialogo(e, j->dia);
            j->entrevistas[e]++;
            feitas++;
        }
    }
}

void ultimo_dia(Jogo *j) {                            /* dia 5: o jogador acusa a bruxa */
    char resposta[100];
    int op;
    mostrar_vila(j);
    printf("Quem e a bruxa\n ");
    ler_linha(resposta, 100);
    minusculas(resposta);
    if (strstr(resposta, "pastora") != NULL)          /* a bruxa e a pastora */
        printf("\nVoce encontrou a bruxa!\n\n");
    else
        printf("\nA bruxa ainda esta a solta...\n\n");

}