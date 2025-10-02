#include <stdio.h>
#include <string.h>
#include <stdlib.h> //USAR FUNÇÕES WINDOWS
#include <locale.h>
#define MAX 8 //ESSES DOIS DEFINES SÃO PRO LIMITE DE JOGADORES E PRO LIMITE DE PARTIDAS.
#define MAXH 32 //DEIXOU O AMBIENTE DE TESTES MUITO MAIS MALEÁVEL.

//DECLARANDO STRUCTS E INICIANDO SISTEMA-------------------------------------------------------------------------------

typedef struct Treinador { //Struct treinador nescessário para o gerenciamento dos jogadores.
    int id;
    char nome[99], pkm[99], cidade[99];
} Treinador;

typedef struct Fila { // Nescessário para poder geraenciarr a fila
    Treinador competidor[MAX];
    int top; //Treinaador é o vetor que estaremos usando. Top, é o auxiliar que temos de saber a posição do ultimo item adicionado.
} Fila;

//Ambos iniciam aa fiia e pilha, é necessário pro sistema funcionar.


void iniciarFila(Fila *p){
    int i;
    for (i = 0; i < MAX; i++){
        p->competidor[i].id = 0;
        strcpy(p->competidor[i].nome, "NONE");  
        strcpy(p->competidor[i].pkm,  "missingno");
        strcpy(p->competidor[i].cidade,  "Area 0");
    }
    p->top = 0;
}

//ADICIONAR E REMOVER COMPETIDORES-----------------------------------------------------------------------------------


int adicionar(Fila *p){ //Aqui, os parametos da função pede a pila e a fila pois já incremento os dois automaticamente. 
    int id;
    char nome[99], pkm[99], cidade[99];

    system("cls"); // Limpa a tela antes da função aparecer. Utilizo isso pra evitar poluição.

    if (p->top == MAX){
        printf("\nERRO: FILA CHEIA!\n");
        system("pause"); // Pausa o output até que o usuário pressione enter. Também é um meio pra evitar poluição.
        return 1;
    }

    printf("\nDigite os dados dos participantes: \n");
    printf("ID: ");
    scanf("%d", &id); getchar(); //getchar após o scanf, porque o scanf deixa no buffer um '\n', que atrapalha ao utilizar fgets.

    printf("TREINADOR: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0'; //strcspn é porque, o fgets tem como padrão \n no final. Utilizo essa função para remove-lo.

    printf("POKÉMON: ");
    fgets(pkm, sizeof(pkm), stdin);
    pkm[strcspn(pkm, "\n")] = '\0';

    printf("CIDADE: ");
    fgets(cidade, sizeof(cidade), stdin);
    cidade[strcspn(cidade, "\n")] = '\0';

    p->competidor[p->top].id = id; // Após coletar os dados, eles são implementados na ultima posição.
    strcpy(p->competidor[p->top].nome, nome);
    strcpy(p->competidor[p->top].pkm,  pkm);
    strcpy(p->competidor[p->top].cidade, cidade);
    p->top++;

    system("cls");
    return 0;
}
    
void editarTreinador(Fila *p) { //Auto explicativo...
    if (p->top == 0) { //isEmpty
        printf("\nNao há competidores cadastrados!\n");
        return;
    }

    int id, opcao;
    char temporario[99]; //Aqui é porque quando queremos alterar um dado, copiamos pra essa variavel. Depois, copiamos a
    //variável temporária para o endereço de memória desejavel.
    printf("\nDigite o ID do treinador que deseja editar: "); //Utilizamos o ID pra evitar erros.
    scanf("%d", &id); getchar();

    int idx = -1; //Padrão para jogador desconhecido
    for (int i = 0; i < p->top; i++) { //Percorre a fila de competidores e procura pelo ID que o usuário digitou
        if (p->competidor[i].id == id) {
            idx = i; //Guardou o endereço do jogador
            break;
        }
    }
    if (idx == -1) { //Padrão para jogador desconhecido
        printf("Treinador com ID %d nao encontrado.\n", id);
        return;
    }

    do { //Aqui o idx que encontramos é utilizado como endereço do competidor que queremos editar informações
        printf("\n--- Editar Treinador %d ---\n", p->competidor[idx].id);
        printf("1. Nome (atual: %s)\n", p->competidor[idx].nome);
        printf("2. Pokémon (atual: %s)\n", p->competidor[idx].pkm);
        printf("3. Cidade (atual: %s)\n", p->competidor[idx].cidade);
        printf("0. Sair da edicao\n");
        printf("Escolha: ");
        scanf("%d", &opcao); getchar();
        //Além de dar a opção de editar, ele mostra o dado que está atualmente.

        switch (opcao) {
        case 1:
            printf("Novo nome: "); //le o nome que colcoamos na entrada e copia pra variaavel temporaria. O mesmos pros casos subsequentes.
            fgets(temporario, sizeof(temporario), stdin);
            temporario[strcspn(temporario, "\n")] = '\0';
            strcpy(p->competidor[idx].nome, temporario);
            break;
        case 2:
            printf("Novo Pokémon: ");
            fgets(temporario, sizeof(temporario), stdin);
            temporario[strcspn(temporario, "\n")] = '\0';
            strcpy(p->competidor[idx].pkm, temporario);
            break;
        case 3:
            printf("Nova cidade: ");
            fgets(temporario, sizeof(temporario), stdin);
            temporario[strcspn(temporario, "\n")] = '\0';
            strcpy(p->competidor[idx].cidade, temporario);
            break;
        case 0:
            printf("Saindo da edicao...\n"); //Podemos desistir de editar. 
            break;
        default:
            printf("Opcao invalida!\n");
        }

        if (opcao != 0) { //Assim, se digitarmos 0, desistimos da edição
            char resp; //Variavel pra, depoois de editarmos, ele pergunta se queremos fazer outra edição
            printf("Deseja editar mais um dado dessa dupla? (s/n): ");
            scanf(" %c", &resp); getchar();
            if (resp == 'n' || resp == 'N') { //Garantir que vai ler maiusculo ou minusculo
                opcao = 0; // FORÇÁ SAIda
            }
        }
    } while (opcao != 0);
}

Treinador remover(Fila *p){ //deQueue
    Treinador removido = {0, "", "", ""}; //Variavel temporaria. Vou retorna-lo para poder exibilo no main.
    int i = 0;

    if (p->top == 0){ //isEmpty
        printf("\nERRO: FILA JÁ ESTÁ VAZIA!\n");
        system("pause");
        return removido;
    } else {
        removido = p->competidor[0]; //Backup da duplá que será removida.
        for (i = 0; i < p->top-1; i++){
            p->competidor[i] = p->competidor[i+1];
        }
        p->top--;
    }
    return removido; //Por isso que consigo mostra-lo no main.
    system("pause");
}

Treinador condenar(Fila *p){//Aqui podemos ecolher uma dupla pra deletar, diferente do deQueue
    Treinador removido = {0, "", "", ""};
    int i = 0, condenado;

    system("cls");

    if (p->top == 0){
        printf("\nERRO: FILA JÁ ESTÁ VAZIA!\n");
        system("pause");
        return removido;
    } else {
        printf("Qual o ID da dupla que você deseja condenar? ");
        scanf("%d", &condenado); getchar(); //Seleciona a dupla que queremos deletar.

        removido = p->competidor[condenado-1];
        for (i = condenado-1 ; i < p->top-1; i++){
            p->competidor[i] = p->competidor[i+1];
        }
        p->top--;
    } //gean te amo <3
    system("cls");
    printf("Dupla %d condenada: %s e %s.\n", removido.id, removido.nome, removido.pkm);
    system("pause");
    return removido;
}

//IMPRIMIR----------------------------------------------------------------------------------------------------------

void printq(Fila *p){ //Imprime fila de duplas.
    int i;
    system("cls");
    printf("\n");
    printf("\nLISTA DE COMPETIDORES----------------------------------------------\n");
    for (i = 0; i < p->top; i++){
        printf("ID: %d, ", p->competidor[i].id);
        printf("NOME: %s, ", p->competidor[i].nome);
        printf("da cidade de %s. ", p->competidor[i].cidade);
        printf("POKÉMON: %s.\n", p->competidor[i].pkm);
    }
    printf("-------------------------------------------------------------------\n");
}
//--------------------------------------------------------------------------------------------------------------------

void menu(){ //Menu deixei como uma função para evitar poluição no main.
        printf("\n------POKKÉN-TOURNAMENT------\n");
        printf(" 1. Inscrever dupla\n");
        printf(" 2. Desinscrever dupla\n");
        printf(" 3. Editar informações da dupla\n");
        printf(" 4. Limpar fila\n");
        printf(" 5. Lista de competidores\n");
        printf("\n");
        printf(" 0. Encerrar sistema\n");
        printf("-----------------------------\n");
}

//--------------------------------------------------------------------------------------------------------------------
int main() {

    setlocale(LC_ALL, ".UTF-8"); //GARANTE que o DIABO do windows vai deixar meu código em PTBR
    system("chcp 65001 > nul"); //Através do CMD, força o windows a a mudar pro padrão UTF-8

    //Declaro minhas variáveis
    Fila fila;
    Treinador removido;
    int op;

    //IMPORTANTE INICIAR SENÃO NÃO DÁ REGGAE
    iniciarFila(&fila);

    //Laço de repetição para o menu funcionar.
    while (1) { //Enquanto while for 1, ele repete o menu
        system("cls");
        menu(); //Chama o menu
        printf("Selecione uma opção: ");
        scanf("%d", &op); getchar();

        switch (op) { //Leque de opções
        case 0:
            system("cls");
            printf("shuting down...\n");
            return 0; //Retoma 0 pro while, quebrando o laço

        case 1: 
            adicionar(&fila);   
            printq(&fila);
            break; //Sei lá, o switch sempre pede isso. Eu só boto. Manda quem pode, obedece quem tem juizo.

        case 2: 
            removido = condenar(&fila); //como disse antes, retornei a variavel pra ca, podendo imprimir o nome de quem foi removido.
            if (removido.id != 0){ //evitar erros
                printf("Removidos: %s e %s!\n", removido.nome, removido.pkm);
                system("pause"); //Deixar o output mais limpo
                printq(&fila);
            } break;
        
        case 3:
        system("cls");
        editarTreinador(&fila);
        break;

        case 4: 
            removido = remover(&fila);
            if (removido.id != 0){
                system("cls");
                printf("Removidos: %s e %s!\n", removido.nome, removido.pkm);
                system("pause");
                printq(&fila);
            } break;

        case 5: 
            printq(&fila);
            system("pause");
            break;

        default:
            printf("Opção inválida!\n");
        }
    }
    return 0;
}
