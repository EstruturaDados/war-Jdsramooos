// ####### DESAFIO Aventureiro --- (22/11) Testado #######
// A missão de implementar a funcionalidade de ataque entre territórios

// --- Adicionando bibliotecas ---
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// --- Constantes Globais --- 
#define TAM_NOME 30
#define TAM_COR 10

// --- Struct ---
typedef struct {
    char Nome[TAM_NOME];
    char cor [10];
    int tropas;
    
} Territorio;

// --- Ataque ---
void atacar(Territorio * atacante, Territorio *defensor){
    // Gerando dois dados com números aleatórios
    int Dado_Atacante = (rand() % 6) + 1;
    int Dado_Defensor = (rand() % 6) + 1;
    printf("Dado do atacante (%s) :%d\n", atacante->Nome, Dado_Atacante);
    printf("Dado do defensor (%s) :%d\n", defensor->Nome, Dado_Defensor);
    printf("--- RESULTADO --- \n");
    if (Dado_Atacante > Dado_Defensor){
        printf("O atacante venceu!\n");
        defensor -> tropas -= 1;    
        printf("A defesa tem %d tropas restantes.\n", defensor -> tropas);

    }else if (Dado_Defensor > Dado_Atacante){
        printf("O defensor venceu!\n");
        atacante -> tropas -= 1;
        printf("O ataque tem %d tropas restantes.\n", atacante -> tropas);

    } else{
        printf("Empate!\n");
    }
    if (defensor -> tropas == 0){
        defensor -> tropas = atacante -> tropas / 2;
        // Arredonda o número para cima se as tropas forem impar
        if (atacante -> tropas % 2 != 0){
            atacante -> tropas = (atacante -> tropas + 1) / 2;
        } else{
            atacante -> tropas = atacante -> tropas / 2;
        }
        // Faz a substituição de cores 
        strcpy(defensor->cor, atacante->cor);
        
    }  
}

void exibirmapa(Territorio *exibicao , int Qtd_Territorios){
    for(int i = 0; i < Qtd_Territorios ; i++){
        printf("Jogador %d: ", i+1); // +1 para burlar a contagem de indice que começa em zero.
        printf("Territorio: %s  ", exibicao[i].Nome);
        printf("Cor dominante: %s  ", exibicao[i].cor);
        printf("Tropas: %d  \n", exibicao[i].tropas);
        printf("----------------\n");
    }
}

// Função do free()
void LiberarMemoria(Territorio *mapa){
    free(mapa);
    }

// Função que limpa após scanf
void Limpascanf(){
    while (getchar() != '\n'); // Limpa o buffer APÓS o scanf("%d") para garantir que o input do próximo ciclo seja lido corretamente
}


// --- Função Principal ---
int main(){
    srand(time(NULL)); // Inicializa o gerador de números aleatórios

    // Pedindo entrada do usuário
    printf("Quantos territorios deseja cadastrar? ");
    int MAX_TERRITORIOS;
    scanf("%d", &MAX_TERRITORIOS);
    Limpascanf();

    // Declaração dinâmica dos vetores
    Territorio *Exercito = (Territorio *)malloc(MAX_TERRITORIOS * sizeof(int));
    if (Exercito == NULL) {
        printf("Erro na alocação de memória.\n");
        return 1; // Sai do programa com código de erro
    }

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
        Limpascanf(); // Limpa o buffer APÓS o scanf("%d") para garantir que o input do próximo ciclo seja lido corretamente
        
        printf("----------------\n");
        printf("Cadastro feito com sucesso! \n");
    }    
    // Exibição dos territórios pós cadastro
    printf("\n--- Informações dos Territórios ---\n");
    exibirmapa(Exercito, MAX_TERRITORIOS);

    //--- Loop da sessão de atacar ---
    int opcao, cont, erro;
    do{
        int ataque, defesa;
        // Começo do Do-while interno
        do{
            // Loop aninhado que só termina com território atacante e defesa diferente
            printf("--- SESSÃO DE ATAQUE ---\n");
            printf("Digite o numero do jogador atacante: ");
            scanf("%d", &ataque);
            Limpascanf();
            printf("\n");

            printf("--- SESSÃO DE DEFESA ---\n");
            printf("Digite o numero do jogador defensor: ");
            scanf("%d", &defesa);
            Limpascanf();
            printf("\n");
            // Verifica se o território do atacante é o mesmo que o território defensor.
            if (ataque == defesa){
                //Imprime que não é permitido atacar o proprio território
                printf("ERRO: Não é permitido atacar o proprio território.\n");
            }

            // Verifica se as tropas do atacante são maiores que 1. se for 1 ou menos, n vai ser feito o ataque
            if (Exercito[ataque - 1].tropas > 1){
                cont = 1;
            } else{
                printf("ERRO: Não tem como atacar outro território com 1 tropa ou menos\n");
                // cont é uma variavel que faz parte da condição de prosseguir no ataque. cont == 0 não prossegue
                cont = 0;
            }
            // Verifica se o atacante e o defensor tiverem apenas 1 tropa ou menos. encerra o loop se a condição for verdadeira
            if (Exercito[ataque - 1].tropas <= 1 && Exercito[defesa - 1].tropas <= 1){
                printf("Encerrando a sessão por número insuficiente de tropas...\n");
                erro = 1;
                break;
            }

        // Fim do do - While interno
        } while(ataque == defesa || cont == 0);
        // Verifica se a condição de impossibilidade de atacar foi atendida. encerra a sessão se for verdadeira
        if (erro == 1){
            break;
        }
        // Chamando o void atacar
        atacar(&Exercito[ataque - 1], &Exercito[defesa - 1]);
        printf("----------------\n");
        printf("--- Informações dos Territórios ---\n");

        // Mapa após os ataques
        exibirmapa(Exercito, MAX_TERRITORIOS);


        // Iteração de possível saída 
        printf("Voce deseja continuar a sessão de ataques? (0 para não ou digite qualquer numero para continuar)");
        scanf("%d", &opcao);
        Limpascanf();

    } while(opcao != 0 );

    // --- Exibição do resultado final. ---
    exibirmapa(Exercito, MAX_TERRITORIOS);

    
    LiberarMemoria(Exercito);
}