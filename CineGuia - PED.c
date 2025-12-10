/*****************************************************************/ 
/* CineGuia - Recomendação de Filmes e Séries                    */
/* Objetivo: Indicar filme ou serie                              */
/* Programadores: Cauã Pacheco, Laura Azeredo e Letícia Diedrich */
/* Trabalho para a disciplina Estrutura de Dados                 */
/*****************************************************************/ 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <windows.h>
#define MAX 31

/***********************************************/ 
/* Definicao da Estrutura                      */
/***********************************************/ 

typedef struct ARVORE {
    int cod;
    char pergunta[1000];
    int escolha_esquerda; 
    int escolha_direita;
    struct ARVORE* esquerda;
    struct ARVORE* direita;
} ARVORE;

/***********************************************/ 
/* Definição das Funções                       */
/***********************************************/

void menu(ARVORE* raiz);
void carregar_arvore(ARVORE* arvb[], const char* filename);
void play(ARVORE* raiz);
void converter_barras(char *barras);
void imprime();
void creditos();
void logo();
void linha();
void fim();

/***********************************************/ 
/* Função Principal                            */
/***********************************************/

int main() {
    setlocale(LC_ALL, "Portuguese"); 

    ARVORE* arvb[100] = {NULL}; // Inicializa arvore binaria
    
    carregar_arvore(arvb, "cineguia.txt");
    
    
    if (arvb[15] != NULL) { // Verifica se o nó raiz (código 15, definido no arquivo de dados) foi carregado
        menu(arvb[15]); 
    } else {
        printf("Erro: Nó raiz não carregado. Verifique seu arquivo de dados.\n");
    }
    
    return 0;
}

void menu(ARVORE* raiz){
	int opcao;	
	do{                                                                // Faz enquanto o usuario não digita 0
		
		logo();
		printf("\n \t+-+ BEM-VINDO AO CINEGUIA! VAMOS COMEÇAR! +-+\n");
		printf("\n[1] Buscar recomendação personalizada\n");
		printf("[2] Ver catálogo completo\n");
		printf("[3] Sobre o projeto\n");
		printf("[0] Para sair \n");
		linha();
		printf("O que deseja fazer?: ");
		scanf("%d", &opcao); // Le a opção escolhida pelo usuário
		fflush(stdin); // Limpar teclado
		linha();
		system("cls");
		switch(opcao){
			case 1:
				play(raiz); // Inicia a busca pela recomendação
				break;
			
			case 2:
				imprime(); // Mostra a lista de recomendações
				break;
			
			case 3:
				creditos(); // Mostra os créditos
				break;
				
			case 0:
				fim(); // Mostra a mensagem de saída
				break;
	
			default: // Se o usuario não digitar 0, 1, 2 ou 3, solicita outra opção
				printf("\nOpção inválida! Tente novamente.\n");
				break;
		}
	} while(opcao != 0); // Enquanto for diferente de 0 não encerra o programa

}

void converter_barras(char *barras) {
    char *origem = barras; // Ponteiro que irá ler a linha do arquivo
    char *destino = barras; // Ponteiro que irá escrever a nova string formatada no mesmo espaço de memória
    
    while (*origem) { // Percorre a string dos arquivos
        
        if (*origem == '\\' && *(origem + 1) == 'n') { // Verifica se encontramos a sequência literal '\' seguido de 'n'
            *destino++ = '\n'; // Escreve o caractere de quebra de linha real
            origem += 2;      // Avança o ponteiro de leitura duas vezes (pula o '\' e o 'n')
        } else {
            *destino++ = *origem++; // Copia o caractere normalmente
        }
    }
    *destino = '\0'; // Finaliza a string com o terminador nulo
}

void play(ARVORE* raiz) {
    ARVORE* atual = raiz;
    int escolha;
    

    while (atual != NULL && (atual->esquerda != NULL || atual->direita != NULL)) { // Loop continua enquanto o nó atual não estiver vazio e tiver pelo menos um filho
		system("cls");
		
		system("cls");
		logo();
		linha();
        printf("%s\n", atual->pergunta); // Imprime a pergunta do nó atual
		linha();
        printf("Digite sua escolha (1 ou 2): ");
        
        // Loop para garantir que a entrada é válida
        if (scanf("%d", &escolha) != 1) {
            printf("\nOpção inválida. Digite apenas 1 ou 2.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        system("cls");

        if (escolha == 1) {
            if (atual->esquerda != NULL) {
                atual = atual->esquerda; // Avança para o nó esquerdo (Filme)
            } else {
                printf("\n Fim do caminho inesperado (Sem nó à esquerda).\n");
                break; 
            }
        } else if (escolha == 2) {
            if (atual->direita != NULL) {
                atual = atual->direita; // Avança para o nó direito (Série)
            } else {
                printf("\n Fim do caminho inesperado (Sem nó à direita).\n");
                break;
            }
        } else {
            printf("\nOpção inválida (%d). Tente novamente, digite 1 ou 2.\n", escolha);
        }
    }
    
    
    if (atual != NULL) { // Chegou em uma folha ou a um ponto final (recomendação)
    	logo();
		linha();
        printf("%s \n", atual->pergunta); // A 'pergunta' da folha é a recomendação
		linha();
        system("pause"); // Pausa a execução até o usuário apertar uma tecla
        system("cls"); // Limpa a tela
    } else {
        printf("\nErro: Não foi possível determinar uma recomendação.\n");
    }
}

void carregar_arvore(ARVORE* arvb[], const char* perg_rec) {
    FILE* file = fopen(perg_rec, "r"); // Abre o arquivo no modo leitura ('r')
    if (!file) { // Checa se o arquivo abriu corretamente, e avisa se não abriu
        printf("Erro ao abrir o arquivo de árvore.\n");
        return;
    }
	char linha[1000];
    int codigo, escolha_esquerda, escolha_direita, i;
    char pergunta[1000];
	
	while (fgets(linha, sizeof(linha), file) != NULL) {
		// Tenta ler 4 valores presentes em cada uma das linhas do arquivo 
	    if (sscanf(linha, "%d \"%[^\"]\" %d %d", &codigo, pergunta, &escolha_esquerda, &escolha_direita) == 4) {
	    	converter_barras(pergunta); // Converte '\n' em quebra de linha
	    	
	        ARVORE* novo_no = (ARVORE*)malloc(sizeof(ARVORE)); // Aloca memória para o novo nodo
	        if (!novo_no) {
	            printf("Erro ao alocar memória.\n");
	            fclose(file);
	            return;
	        }
	        // Realiza os apontamentos necessários
	        novo_no->cod = codigo;
	        strcpy(novo_no->pergunta, pergunta);
	        novo_no->escolha_esquerda = escolha_esquerda;
	        novo_no->escolha_direita = escolha_direita;
	        novo_no->esquerda = NULL;  // Inicializa os ponteiros como nulos
	        novo_no->direita = NULL;
	
	        arvb[codigo] = novo_no;  // Armazena o nodo atual no array
	    	} 
		}
		fclose(file);  // Fecha o arquivo
			
	    // Conecta os nodos da árvore
	    for (i = 0; i < 100; i++) {
	        if (arvb[i] != NULL) {
	            if (arvb[i]->escolha_esquerda != -1) { // -1 significa que não há filho
	                arvb[i]->esquerda = arvb[arvb[i]->escolha_esquerda]; // Conecta o ponteiro "esquerda" ao nó cujo código é "escolha_esquerda"
	            }
	            if (arvb[i]->escolha_direita != -1) {
	                arvb[i]->direita = arvb[arvb[i]->escolha_direita]; // Conecta o ponteiro "direita" ao nó cujo código é "escolha_direita"
	            }
	        }
	    }
}

void creditos(){
	system("cls");
	logo();
	printf("\n \t\t     +-+ SOBRE O PROJETO +-+\n\n");
    printf("CineGuia - Sistema de Recomendação de Filmes e Séries\n");
    printf("Desenvolvido por:\n\n");
    printf("\033[31m"); // ---- INÍCIO DO VERMELHO ----
    printf("-> Cauã Pacheco\n");
    printf("-> Laura Azeredo\n");
    printf("-> Letícia Diedrich\n");
    printf("\033[0m"); // ---- FIM DO VERMELHO ----
    printf("\nTrabalho para a disciplina de\n");
    printf("-> Estrutura de Dados <-\n");
    printf("\nUtiliza Árvore Binária para tomar\n");
    printf("decisões referente a escolha de filmes \ne séries, com o objetivo de recomendar \num conteúdo para o usuário assistir.\n");
    linha();
    system("pause");
    system("cls");
}

void imprime() {
	
	char leitura[1000];
	int cod, i = 0, y = 0;
	char rec[1000];
	ARVORE* xerox[40]; // Array auxiliar para armazenar temporariamente as recomendações

	FILE* file = fopen("catálogo.txt", "r"); // Abre o arquivo no modo leitura ('r')
    if (!file) { // Checa se o arquivo abriu corretamente, e avisa se não abriu
        printf("Erro ao abrir o arquivo de árvore.\n");
        return;
    }else{
		while (fgets(leitura, sizeof(leitura), file) != NULL) {
		    if (sscanf(leitura, "%d \"%[^\"]\"", &cod, &rec) == 2) { // Lê o código e o nome da recomendação do catálogo
		    	xerox[i] = malloc(sizeof(ARVORE)); // Aloca memória para um novo item
		        xerox[i]->esquerda = NULL;  // Inicializa os ponteiros como nulo
		        xerox[i]->direita = NULL;
		        xerox[i]->cod = cod;
		        strcpy(xerox[i]->pergunta, rec);
		        i++;
			}else{
				printf("Erro ao ler catálogo!");
			}
		}
	}
	
	fclose(file);  // Fecha o arquivo
	
	system("cls");
	logo();
	printf("\n \t\t        +-+ CATÁLOGO +-+\n");
	linha();
	for (y = 0; y < i; y++) { // Imprime todos os itens do catálogo lidos
		printf("%d: %s\n", xerox[y]->cod, xerox[y]->pergunta);
	}
	linha();
	system("pause");
    system("cls");
    
}

void logo(){
	printf("\033[31m"); // ---- INÍCIO DO VERMELHO ----
	
	printf("+-------------------------------------------------------------------+\n");
	printf("¦                                                                   ¦\n");
	printf("¦  ¦¦¦¦¦¦+ ¦¦+ ¦¦¦+   ¦¦+ ¦¦¦¦¦¦¦+  ¦¦¦¦¦¦+  ¦¦+   ¦¦+ ¦¦+ ¦¦¦¦¦+   ¦\n");
	printf("¦ ¦¦+----+ ¦¦¦ ¦¦¦¦+  ¦¦¦ ¦¦+----+ ¦¦+----+  ¦¦¦   ¦¦¦ ¦¦¦ ¦¦+--¦¦+ ¦\n");
	printf("¦ ¦¦¦      ¦¦¦ ¦¦+¦¦+ ¦¦¦ ¦¦¦¦¦+   ¦¦¦  ¦¦¦+ ¦¦¦   ¦¦¦ ¦¦¦ ¦¦¦¦¦¦¦¦ ¦\n");
	printf("¦ ¦¦¦      ¦¦¦ ¦¦¦+¦¦+¦¦¦ ¦¦+--+   ¦¦¦   ¦¦¦ ¦¦¦   ¦¦¦ ¦¦¦ ¦¦+--¦¦¦ ¦\n");
	printf("¦ +¦¦¦¦¦¦+ ¦¦¦ ¦¦¦ +¦¦¦¦¦ ¦¦¦¦¦¦¦+ +¦¦¦¦¦¦++ +¦¦¦¦¦¦++ ¦¦¦ ¦¦¦  ¦¦¦ ¦\n");
	printf("¦  +-----+ +-+ +-+  +---+ +------+  +-----+   +-----+  +-+ +-+  +-+ ¦\n");
	printf("¦                                                                   ¦\n");
	printf("+-------------------------------------------------------------------+\n");
	
	printf("\033[0m"); // ---- FIM DO VERMELHO ----
}

void linha(){
	printf("\033[34m"); // ---- INÍCIO DO AZUL ----
	printf("\n+-------------------------------------------------------------------+\n \n");
	printf("\033[0m"); // ---- FIM DO AZUL ----
}

void fim(){
	logo();
	printf("\033[34m"); // ---- INÍCIO DO AZUL ----
	printf("\n \t    +-+ OBRIGADA POR UTILIZAR O CINEGUIA! +-+\n");
	printf("\033[0m"); // ---- FIM DO AZUL ----
}
