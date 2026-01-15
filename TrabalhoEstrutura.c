#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>


#define TAMANHO_TABELA 10
// Estrutura que representa um estudante
typedef struct Estudante {
    int matricula;
    char nome[50];
    struct Estudante *prox;
} Estudante;
// Tabela Hash (array de ponteiros)
Estudante *tabelaHash[TAMANHO_TABELA];
// Função hash
int funcaoHash(int matricula) {
    return matricula % TAMANHO_TABELA;
}
// Inicializa a tabela hash
void inicializarTabela() {
	
	
	int  i;
	
     for (i = 0; i < TAMANHO_TABELA; i++) {
        tabelaHash[i] = NULL;
    }
}
// Verifica se a matrícula já existe
int matriculaExiste(int matricula) {
    int indice = funcaoHash(matricula);
    Estudante *atual = tabelaHash[indice];
    while (atual != NULL) {
        if (atual->matricula == matricula) {
            return 1; // matrícula encontrada
        }
        atual = atual->prox;
    }
    return 0; // matrícula não encontrada
}
// Insere um estudante na tabela hash
void inserirEstudante(int matricula, char nome[]) {
    if (matriculaExiste(matricula)) {
        printf("\n? Erro: Matrícula %d já cadastrada!\n", matricula);
        return;
    }
    int indice = funcaoHash(matricula);
    Estudante *novo = (Estudante *)malloc(sizeof(Estudante));
    novo->matricula = matricula;
    strcpy(novo->nome, nome);
    novo->prox = tabelaHash[indice];
    tabelaHash[indice] = novo;
    printf("\n? Estudante cadastrado com sucesso!\n");
}
// Exibe todos os estudantes cadastrados
void listarEstudantes() {
    printf("\n?? LISTA DE ESTUDANTES CADASTRADOS:\n");
    
    int i;
    
    for (i = 0; i < TAMANHO_TABELA; i++) {
        Estudante *atual = tabelaHash[i];
        if (atual != NULL) {
            printf("Posição %d:\n", i);
            while (atual != NULL) {
                printf("  Matrícula: %d | Nome: %s\n", atual->matricula, atual->nome);
                atual = atual->prox;
            }
        }
    }
}
// Função principal
int main() {
	
	setlocale(LC_ALL, "PORTUGUESE");
    int opcao, matricula;
    char nome[50];
    inicializarTabela();
    do {
        printf("\n===== SISTEMA DE CADASTRO DE ESTUDANTES =====");
        printf("\n1. Cadastrar estudante");
        printf("\n2. Listar estudantes");
        printf("\n0. Sair");
        printf("\nEscolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // limpar buffer
        switch (opcao) {
            case 1:
                printf("\nDigite o nome do estudante: ");
                fgets(nome, 50, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                printf("Digite o número de matrícula: ");
                scanf("%d", &matricula);
                inserirEstudante(matricula, nome);
                break;
            case 2:
                listarEstudantes();
                break;
            case 0:
                printf("\nEncerrando o sistema...\n");
                break;
            default:
                printf("\n?? Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}
