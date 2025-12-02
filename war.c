// ####### DESAFIO NOVATO --- (17/11) Testado #######
// Sua missão é construir uma base de dados de territórios utilizando uma estrutura de dados composta.

// --- Adicionando bibliotecas ---
#include <stdio.h>
#include <string.h>

// --- Constantes Globais --- 
#define MAX_TERRITORIOS 5
#define TAM_NOME 30
#define TAM_COR 10

// --- Struct ---
typedef struct {
    char Nome[TAM_NOME];
    char cor [10];
    int tropas;
    
} Territorio;

// --- Função Principal ---
int main(){
    // --- Declaração de Vetor na Strict ---
    Territorio Exercito[MAX_TERRITORIOS];
    // --- Laço de interação com o usuário no cadastro de cada território. ---
    for(int i = 0; i < MAX_TERRITORIOS; i++){
        printf("----------------\n");
        printf("CADASTRO\n");

        printf("Digite o nome do territorio: ");
        fgets(Exercito[i].Nome, TAM_NOME, stdin);
        Exercito[i].Nome[strcspn(Exercito[i].Nome, "\n")] = '\0';
        printf("Digite a cor dominante do territorio: ");
        scanf("%s", Exercito[i].cor);

        printf("Digite a quantidade de tropas: ");
        scanf("%d", &Exercito[i].tropas);
        while (getchar() != '\n'); // Limpa o buffer APÓS o scanf("%d") para garantir que o input do próximo ciclo seja lido corretamente
        
        printf("----------------\n");
        printf("Cadastro feito com sucesso! \n");
    }    
    
    // --- Exibição do resultado. ---
    printf("\n--- Informações dos Territórios ---\n");
    for(int i = 0; i < MAX_TERRITORIOS; i++){
        printf("----------------\n");
        printf("Jogador %d: \n", i+1); // +1 para burlar a contagem de indice que começa em zero.
        printf("Territorio: %s\n", Exercito[i].Nome);
        printf("Cor dominante: %s\n", Exercito[i].cor);
        printf("Tropas: %d\n", Exercito[i].tropas);
        printf("----------------\n");
    }
}
