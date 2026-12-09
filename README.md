Nomes: Juliana e Rafaela Azevedo
Um jogo de caça as bruxas onde o usuário deverá dialogar com 5 personagens e descobrir quem dentre eles é a bruxa.
O jogador terá cinco dias para entrevistar os moradores de uma vila, podendo ter acesso a seu histórico(ficha de personagem) e no final de cada dia
poderá deixar uma anotação salva sobre suas suspeitas.
O código foi programado no online gdb, sendo executados na seguinte ordem: main.c, jogo.h, menu.c, funcoes.c, personagem.c e anotacoes.c.
Dentre os arquivos temos:
Main.c: chama o jogo para ser executado.
jogo.h: mostra as principais funções que vão ser chamadas.
menu.c: cuida do menu principal, de começar um jogo novo e de controlar cada dia (investigação nos dias 1 a 4, acusação no dia 5).
funções.c: lê o teclado, salva e carrega o progresso e mostra as telas do jogo (entrevistas, perguntas e acusação final).
personagem.c: guarda os dados da história (personagens, perguntas, respostas e textos dos dias) e cuida das fichas.
anotacoes.c: grava e mostra as anotações de suspeitas do jogador.
Principais struts utilizadas:
struct:jogo e personagem, essas informações estão no arquivo jogo.h.
Função arquivo:
main	
menu_principal
novo_jogo
jogar_dia
investigar_dia
dialogo
ultimo_dia
salvar_jogo / carregar_jogo
ler_linha 
ler_numero 
minusculas
mostrar_vila 
anunciar_dia 
mostrar_arquivo
mostrar_ficha 
guardar_ficha
buscar_ficha 
menu_fichas
fazer_anotacao 
menu_anotacoes
Arquivos utilizados para armazenamento:
save.txt
fichas.txt
anotacoes.txt
Regras de negócio implementadas:
O jogo tem 5 personagens e 5 dias: 4 de investigação e o 5º para acusar a bruxa.
Em cada dia de investigação o jogador faz 2 entrevistas e não pode entrevistar o mesmo personagem duas vezes no mesmo dia.
Em cada entrevista o jogador faz as 2 perguntas (A e B), em qualquer ordem, sem repetir.
As perguntas e respostas mudam a cada dia, ficando mais diretas nos últimos dias.
A ficha do personagem aparece só na primeira entrevista e fica guardada para consulta.
No fim de cada dia de investigação, o jogador escreve uma anotação (pode deixar vazia).
No dia 5 o jogador digita quem é a bruxa. A resposta certa é a pastora, e a comparação ignora maiúsculas e minúsculas.
O progresso é salvo automaticamente no fim de cada dia, e o jogador pode continuar depois.
Ao terminar o jogo, o save.txt é apagado. Fichas e anotações continuam.
Iniciar um novo jogo apaga o save, as fichas e as anotações antigas.
Se o jogador não digitar o nome, o jogo usa "Caçador".
Anotações pelo menu só podem ser escritas depois do primeiro dia.
A busca de ficha exige pelo menos 3 letras e só mostra fichas de personagens já entrevistados.
Entradas inválidas (letras no lugar de números, opções inexistentes, pergunta repetida) são tratadas com mensagem, sem travar o programa.
Principais decisões tomadas durante o desenvolvimento:
Modularização: o código foi dividido em vários arquivos .c com um jogo.h em comum, para ficar mais organizado e dividir o trabalho entre os integrantes.
Dados separados da lógica: personagens, perguntas e respostas ficam em personagens.c. Dá para mudar a história sem mexer nas regras do jogo.
Constantes com #define: PERSONAGENS, DIA_FINAL, DIAS e POR_DIA ficam em um lugar só, e uma regra pode ser alterada em um ponto.
Perguntas e respostas em matrizes: a estrutura [personagem][dia][A/B] permite buscar o texto certo direto pelos índices, sem vários if.
Leitura de teclado com fgets em vez de scanf, para evitar problemas com o Enter que sobra no buffer. ler_numero devolve -1 quando a entrada não é número.
