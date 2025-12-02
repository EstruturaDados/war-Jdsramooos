// --- Desafio Mestre testado --- 
// --- Adicionando bibliotecas ---
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// --- Constantes Globais --- 
#define TAM_NOME 30
#define TAM_COR 10
#define TAM_MAX_MISSAO 100


// --- Struct ---
typedef struct {
    char Nome[TAM_NOME];
    char cor [10];
    int tropas;
    char *missao;
    
} Territorio;

// --- Missões ---
void atribuirMissao(char* destino, char* missoes[], int totalMissoes){
    int numero_sorteado = rand() % totalMissoes;
    strcpy(destino, missoes[numero_sorteado]);
    
    
}

void exibirmapa(Territorio *exibicao , int Qtd_Territorios){
    printf("\n--- Informações dos Territórios ---\n");
    printf("----------------\n");
    for(int i = 0; i < Qtd_Territorios ; i++){
        printf("Jogador %d: ", i+1); // +1 para burlar a contagem de indice que começa em zero.
        printf("Territorio: %s  ", exibicao[i].Nome);
        printf("Cor dominante: %s  ", exibicao[i].cor);
        printf("Tropas: %d  \n", exibicao[i].tropas);
        printf("----------------\n");
    }
}

// --- Ataque ---
void atacar(Territorio * atacante, Territorio *defensor){
    // Gerando dois dados com números aleatórios
    
    int Dado_Atacante = (rand() % 6) + 1;
    int Dado_Defensor;
    if (defensor -> tropas >= 1){
        Dado_Defensor = (rand() % 6) + 1;
    } else{
        Dado_Defensor = 0;
    }
    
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

int verificarMissao(char* missao, Territorio* mapa, int tamanho, int indice){
    char *MinhaCor = mapa[indice].cor;
    int contagem = 0;

    for(int i = 0; i < tamanho; i++){
        // strcmp retorna 0 se as strings forem iguais
        if(strcmp(mapa[i].cor, MinhaCor) == 0){
            contagem++;
        }
    }
    // strstr procura se a frase "Conquiste 1" existe dentro da missão do jogador
    if (strstr(missao, "Conquiste 1") != NULL) {
    if (contagem >= 2) {
            return 1; // Verdadeiro: Ganhou!
        }
    }
    return 0; // Falso: Ainda não ganhou
}

// Função que limpa após scanf
void Limpascanf(){
    while (getchar() != '\n'); // Limpa o buffer APÓS o scanf("%d") para garantir que o input do próximo ciclo seja lido corretamente
}
// --- Função Principal ---
int main(){
    srand(time(NULL)); // Inicializa o gerador de números aleatórios

    // ##### Declaração de variaveis #####
    char *Cores[] = {"Branco", "Azul", "Vermelho", "Preto", "Verde"};
    char *Lista[] = {
        "Conquiste 1 território",
        "Conquiste o território com mais tropas",
        "Controle o territorio vizinho", 
        "Destrua o exercito 1 (Não precisa ser vc o finalizador)", 
        "Domine o territorio do 1° jogador"
    };
    
    // ### Jogadores no tabuleiro ###
    printf("Quantos territorios deseja cadastrar? ");
    int MAX_TERRITORIOS;
    scanf("%d", &MAX_TERRITORIOS);
    Limpascanf();

    // ### Cadastrando um sistema de armazenamento para as cores ###
    int total_cores = 5;
    int *CoresUsadas = (int *) calloc(total_cores, sizeof(int));
    if (MAX_TERRITORIOS > total_cores) {
        printf("ERRO FATAL: Impossivel cadastrar %d jogadores com apenas %d cores.\n", MAX_TERRITORIOS, total_cores);
        return 1;
    }

    // --- Declaração dinâmica dos vetores para territórios ---
    Territorio *Exercito = (Territorio *)malloc(MAX_TERRITORIOS * sizeof(Territorio));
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
        
        // --- Estrutura para sortear as cores deste jogador ---
        int indice_sorteado;
        do {
            indice_sorteado = rand() % total_cores;
            
        } while (CoresUsadas[indice_sorteado] == 1);
        CoresUsadas[indice_sorteado] = 1;
        strcpy(Exercito[i].cor, Cores[indice_sorteado]);
        // --- Essa estrutura foi para definir as cores ---
        
        // --- Iteração para obter as tropas ---
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &Exercito[i].tropas);
        Limpascanf(); // Limpa o buffer APÓS o scanf("%d") para garantir que o input do próximo ciclo seja lido corretamente

        // --- Declaração dinamica dos vetores para missão ---
        Exercito[i].missao = (char *) malloc(TAM_MAX_MISSAO * sizeof(char));
        atribuirMissao(Exercito[i].missao, Lista, 5);
        printf("----------------\n");
        printf("Cadastro feito com sucesso! \n");
    }

    exibirmapa(Exercito, MAX_TERRITORIOS);

    int indice_escolhido = 0;
    char *MissaoExibida = Lista[indice_escolhido];
    printf("%s\n", MissaoExibida);

    //--- Loop da sessão de atacar ---
    int cont, Atacante;
    do{
        int ataque, defesa;
        // Começo do Do-while interno
        while(1){
            printf("\nQuem ataca? (ID 1-%d): ", MAX_TERRITORIOS); scanf("%d", &ataque);
            Limpascanf();
            printf("Quem defende? (ID 1-%d): ", MAX_TERRITORIOS); scanf("%d", &defesa);
            Limpascanf();

            // Ajuste de índice (Usuário digita 1, vetor é 0)
            int Indice_Atacante = ataque - 1;
            int Indice_Defesa = defesa - 1;
            Atacante = Indice_Atacante;
            

            if (ataque == defesa) 
                printf("Erro: Auto-ataque proibido.\n");
            else if (Exercito[Indice_Atacante].tropas <= 1) 
                printf("Erro: Tropas insuficientes (Minimo 2).\n");
                //--- Verifica se atacante e defensor está dentro da margem de jogadores no jogo ---
            else if (Indice_Atacante < 0 || Indice_Atacante >= MAX_TERRITORIOS || Indice_Defesa < 0 || Indice_Defesa >= MAX_TERRITORIOS)
                printf("Erro: Jogador inexistente.\n");
            else 
                break; 
        }
        
        // Chamando o void atacar
        atacar(&Exercito[ataque - 1], &Exercito[defesa - 1]);
        
        // Mapa após os ataques
        exibirmapa(Exercito, MAX_TERRITORIOS);
        
        cont = verificarMissao(MissaoExibida, &Exercito[Atacante], MAX_TERRITORIOS, Atacante);
            if (cont == 1){
                printf("O jogador %d venceu.", ataque);
            }
        // --- Respectivamente: Missão exibida, atacante e todos os territórios do game ---

        
        
    } while(cont == 0);

    // --- Free (Obrigatório) ---
    for(int i = 0; i < MAX_TERRITORIOS; i++){
        free(Exercito[i].missao); // Libera cada string
    }
    free(CoresUsadas);

    free(Exercito);
}