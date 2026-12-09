#include "jogo.h"

/* ---------------- DADOS ---------------- */
/* vetor de structs: 0 pastora, 1 ferreiro, 2 velha, 3 padre, 4 donzela */
Personagem personagens[PERSONAGENS] = {
    {"a pastora", 44,
     "Uma senhora que perdeu o marido devido a tuberculose e nao tem filhos. Cuida sozinha das suas ovelhas. Antes ia a igreja aos domingos rezar pela alma do marido, mas anda cada vez mais reclusa.",
     "Cuida das ovelhas de sua fazenda para vender a la delas.",
     "Ela suspeita que o ferreiro esteja envolvido com coisas \"estranhas\"."},
    {"o ferreiro", 51,
     "Homem forte e calado que chegou a vila ha dez anos. Vive sozinho perto da forja e quase nao conversa com ninguem.",
     "Faz ferraduras, ferramentas e panelas de ferro.",
     "Ele desconfia que a velha anda fazendo coisas estranhas com ervas."},
    {"a velha", 78,
     "A mulher mais idosa da vila. Ela nunca se casou ou teve filhos e é conhecida na vila pelos seus conhecimentos sobre ervas",
     "Curandeira.",
     "Ela acha que o padre esconde algo no cemiterio."},
    {"o padre", 60,
     "Cuida da igreja ha trinta anos. E muito respeitado, mas anda mais recolhido desde que as colheitas comecaram a falhar.",
     "Celebra as missas e aconselha os moradores.",
     "Ele tem medo da pastora, que deixou de frequentar as missas."},
    {"a donzela", 19,
     "Jovem filha de um comerciante ja falecido. Vive com a tia e é conhecida pela beleza e por passear sozinha pelos campos.",
     "Borda e vende tecidos na feira.",
     "Ela diz que a pastora anda nervosa e que fala com os mortos."}
};

/* matriz: perguntas[personagem][dia][0 = pergunta A, 1 = pergunta B] */
const char *perguntas[PERSONAGENS][DIAS][2] = {
    {   /* pastora */
        {"Onde você estava ontem ao anoitecer?", "A senhora tem notado algo estranho na vila nos ultimos dias?"},
        {"O gado dos vizinhos adoece, mas as suas ovelhas continuam fortes. Por qual razão?", "Quem na vila seria capaz de fazer um pacto com o diabo?"},
        {"Disseram que a senhora nao vai mais a igreja. O que a afastou de Deus?", "O ferreiro diz ter visto a senhora falando em línguas estranhas."},
        {"Dizem que a senhora anda falando com os mortos no cemitério da cidade, isso é verdade?", "A senhora fez um pacto para trazer o seu marido de volta?"}
    },
    {   /* ferreiro */
        {"O que o senhor faz em sua forja?", "O senhor percebeu algo diferente na vila desde que o gado comecou a adoecer?"},
        {"Viu algo estranho acontecer ontem a noite?", "Dizem que o senhor nunca vai a igreja. O que o senhor tem contra a fe do povo?"},
        {"O senhor já pediu ajuda do diabo para forjar algo?", "As pessoas dizem que o senhor não sai de sua forja. Por que?"},
        {"Você suspeita que alguém na vila esteja sendo influenciado pelo desejo do pecado?", "Confesse! Foi o senhor quem amaldiçoou o gado e as colheitas?"}
    },
    {   /* velha */
        {"Por que a senhora vive aqui sozinha?", "O que a senhora acha dessas doencas que atacam o gado?"},
        {"A senhora sai para colher ervas ao anoitecer. Viu alguem no bosque ou no caminho?", "A senhora já viu o diabo?"},
        {"Dizem que a senhora fala sozinha no bosque, a noite. Com quem fala, se nao com o diabo?", "O ferreiro desconfia da senhora e de suas ervas."},
        {"Viu alguma coisa incomum?", "Se não a senhora, quem poderia ser a bruxa?"}
    },
    {   /* padre */
        {"Padre, como o povo tem se comportado nas missas desde que as colheitas falharam?", "O senhor notou alguem que deixou de frequentar a igreja?"},
        {"O senhor reza ate tarde na igreja. Ouviu algo estranho do lado de fora durante a noite?", "O senhor disse que a pastora evita a igreja. Que sinais o fazem desconfiar dela?"},
        {"O povo conta que o senhor anda entre as tumbas de noite. O que o senhor procura no cemiterio?", "Um padre que escuta os pecados do povo guarda segredos perigosos. O que o senhor esconde?"},
        {"Confesse! O senhor conhece a bruxa e a protege sob o segredo da confissao?", "Jure sobre a Biblia: quem é a bruxa?"}
    },
    {   /* donzela */
        {"A senhorita passeia sozinha pela floresta. Por que?", "Como a senhorita ve as pessoas da vila ultimamente?"},
        {"Onde a senhorita estava ontem de noite?", "A pastora diz que estava dormindo. A senhorita tem certeza do que viu?"},
        {"Dizem que você conspira contra as pessoas desta vila, isso é verdade?", "Por que a senhorita acusa a pastora? Que rancor ha entre as duas?"},
        {"Confesse! A senhorita já se deitou com o diabo?", "Jure sobre a Biblia: quem e a bruxa?"}
    }
};

/* matriz: respostas[personagem][dia][0 = resposta A, 1 = resposta B] */
const char *respostas[PERSONAGENS][DIAS][2] = {
    {   /* pastora */
        {"Estava dormindo em minha casa.", "Eu suspeito que o ferreiro esteja envolvido com coisas estranhas."},
        {"Cuido delas com carinho, lhes mantenho fortes com um bom pasto.", "O ferreiro, aquele homem perverso vai acabar com todos nós!"},
        {"Eu nao me afastei de Deus..., mas desde que meu marido morreu tenho perdido a fé.", "Eu? Nunca!"},
        {"As pessoas nesta vila não são confiáveis...", "Eu apenas fiz o necessário para ter meu marido de volta..."}
    },
    {   /* ferreiro */
        {"Faço ferraduras, cercados, ferramentas, qualquer coisa que me paguem para fazer.", "A velha anda muito misteriosa ultimamente. Sai com a cesta ao anoitecer e volta sem dizer de onde vem."},
        {"Vi uma fogueira acesa tarde da noite, perto da casa da pastora.", "Nada contra a fé. A velha conhece ervas que ninguém mais conhece..."},
        {"Nunca pedi ajuda alguma, nem para Deus.", "Gosto de passar meu tempo fazendo coisas mais úteis do que falar com estas pessoas."},
        {"A pastora anda falando entre as tumbas, talvez esteja procurando reviver seu marido morto.", "Não sou quem você deveria estar acusando... Olhe para as coisas estranhas que acontecem no pasto!"}
    },
    {   /* velha */
        {"Prefiro o silencio da floresta à companhia de certas pessoas.", "Nao ha erva que cure o que mata esse gado. Isso não é doença, é feitiço. E há alguém nesta vila que se veste de cordeiro, mas não passa de uma bruxa!"},
        {"Vi o padre atravessando o cemiterio quando a lua ja ia alta. E, la pelo bosque, uma lamparina de quem nao queria ser vista.", "E que aparência teria o diabo? Ele está entre nós, mas não tão terrível quanto pensa..."},
        {"Quem fala com criaturas estranhas é a pastora, que vive ajoelhada na tumba do marido, esperando resposta.", "Tudo que sei uso para ajudar os outros, até mesmo os vermes que inventam calúnias sobre mim."},
        {"Pergunte ao padre o que ele faz no cemiterio de noite.", "Nem todo cordeiro é cordeiro, caçador. Olhe bem para quem cuida dos rebanhos."}
    },
    {   /* padre */
        {"Com medo. Muitos vem rezar, outros evitam a igreja. O medo se espalha mais rápido que a fé.", "Tenho reparado que a pastora anda distante da igreja."},
        {"Ouvi passos leves perto do poço da vila, mas nao vi ninguém.", "Ela não reza mais para Deus... ela foge da cruz e se abriga no fogo."},
        {"Vou rezar pelos mortos, não há segredo nisso. E lá encontrei velas pretas acesas sobre a tumba do marido da pastora, que Deus o tenha.", "Escondo o que a confissão me obriga a esconder. Direi apenas que alguém me pediu para rezar pelos mortos... e depois pediu algo que eu nao pude atender."},
        {"Jamais protegeria o mal! Minha fé é minha defesa. Quem me acusa deveria olhar para quem nunca vai a missa.", "Que Deus me perdoe, mas a pastora me inspira muito medo: ela evita a água benta e desvia o olhar da cruz. E, se eu estiver errado, procure quem abandonou o rebanho da igreja para cuidar so do proprio."}
    },
    {   /* donzela */
        {"Gosto do ar livre e gosto ainda mais de me manter longe do mal que afeta nossa vila.", "Assustadas. E a pastora anda muito nervosa. Mal olha nos olhos de quem passa."},
        {"Em casa, bordando a luz de vela. Mas da janela vi a pastora fora de casa, atravessando o campo com uma lamparina, falando sozinha.", "Tenho! Ela vive sozinha, ninguém sabe o que faz com tantas ovelhas."},
        {"Que absurdo! Eu nunca desejaria mal a alguém desta vila!", "Nenhum rancor! Desde que o marido morreu ela fala com os mortos. Eu a ouvi chamar pelo nome dele."},
        {"Eu jamais me deitaria com algo tão vil quanto o demonio!", "Se me obrigarem a escolher, escolho a pastora. Eu nao tenho nada a esconder, juro por tudo o que é mais sagrado."}
    }
};

/* vetor de strings: texto de abertura de cada dia */
const char *intro_dia[DIA_FINAL] = {
    "A vila de Paranapiacaba acorda sob um ceu pesado. As colheitas falham e o gado adoece. O povo murmura que ha uma bruxa entre eles, e pede a sua ajuda.",
    "Uma neblina espessa cobre as ruas. Durante a noite, moradores juram ter visto uma luz balancando no escuro. A desconfianca cresce.",
    "O sino da igreja tocou sozinho de madrugada. Ninguem ousa admitir que ouviu. Os vizinhos ja evitam se olhar nos olhos.",
    "Uma crianca amanheceu ardendo em febre sem causa conhecida. O povo, em panico, exige uma fogueira ainda esta semana. Resta pouco tempo.",
    "O povo se reuniu na praca, tochas acesas. Chegou a hora: voce deve apontar a bruxa."
};

/* ---------------- FICHAS DOS PERSONAGENS ---------------- */
void mostrar_ficha(int p) {                           /* mostra a ficha na tela */
    printf("\n--- Ficha de personagem: %s ---\n", personagens[p].nome);
    printf("Idade: %d anos\n", personagens[p].idade);
    printf("Contexto: %s\n", personagens[p].contexto);
    printf("Ocupacao: %s\n", personagens[p].ocupacao);
    printf("Acusacao: %s\n", personagens[p].acusacao);
}

void guardar_ficha(int p) {                           /* grava a ficha no arquivo fichas.txt */
    FILE *f = fopen("fichas.txt", "a");
    if (f == NULL) { printf("Nao foi possivel registrar a ficha.\n"); return; }
    fprintf(f, "--- Ficha: %s ---\n", personagens[p].nome);
    fprintf(f, "Idade: %d anos\n", personagens[p].idade);
    fprintf(f, "Contexto: %s\n", personagens[p].contexto);
    fprintf(f, "Ocupacao: %s\n", personagens[p].ocupacao);
    fprintf(f, "Acusacao: %s\n\n", personagens[p].acusacao);
    fclose(f);
}

void buscar_ficha(void) {                             /* procura a ficha de um personagem pelo nome */
    char nome[50], copia[50], titulo[100], linha[600];
    int i, achado = -1, mostrou = 0, lendo = 0;
    FILE *f;

    printf("\nNome do personagem: ");
    ler_linha(nome, 50);
    minusculas(nome);
    if (strlen(nome) < 3) { printf("Digite pelo menos 3 letras do nome.\n"); return; }

    for (i = 0; i < PERSONAGENS && achado == -1; i++) {
        strcpy(copia, personagens[i].nome);
        minusculas(copia);
        if (strstr(copia, nome) != NULL) achado = i;
    }
    if (achado == -1) { printf("Personagem nao encontrado.\n"); return; }

    sprintf(titulo, "--- Ficha: %s ---", personagens[achado].nome);
    f = fopen("fichas.txt", "r");
    if (f != NULL) {
        while (fgets(linha, 600, f) != NULL) {
            linha[strcspn(linha, "\n")] = '\0';
            if (lendo == 0 && strcmp(linha, titulo) == 0) {   /* achou o comeco da ficha */
                lendo = 1;
                mostrou = 1;
                printf("\n");
            }
            if (lendo == 1) {
                if (linha[0] == '\0') break;                  /* linha vazia = fim da ficha */
                printf("%s\n", linha);
            }
        }
        fclose(f);
    }
    if (mostrou == 0) printf("Voce ainda nao entrevistou %s.\n", personagens[achado].nome);
}

void menu_fichas(void) {
    int op;
    do {
        printf("\n=== FICHAS DOS PERSONAGENS ===\n1 - Buscar ficha por nome\n0 - Voltar\nEscolha: ");
        op = ler_numero();
        if (op == 1) buscar_ficha();
        else if (op != 0) printf("Opcao invalida.\n");
    } while (op != 0);
}