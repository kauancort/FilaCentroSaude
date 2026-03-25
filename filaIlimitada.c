#include <stdio.h>
#include <stdlib.h> //trabalha com a fila, da o malloc pra salvar na memoria e o free pra liberar na memoria
#include <string.h>
#include <stdbool.h>

//fila encadeada, está muito presente no word, podendo gerar infinitas paginas
int number = 0;
bool isPreferential;
bool lastPreferential = false;

typedef struct WaitingLine {
    int password;
    char name[15];
    bool isPreferential;
    struct WaitingLine *next; //serve para apontar para o próximo elemento da fila.
    
} WaitingLine;

//fila 
typedef struct {
    WaitingLine *first;
    WaitingLine *end;
    int TotalNumberCalls;
    
    
} Queue;

//inicializar a fila:
void initQueue (Queue *q) {
    
    q->first = NULL;
    q->end = NULL;
    q->TotalNumberCalls = 0;
}


int empty(Queue *q) {

    return(q->first == NULL);
}

//novo cliente na fila:

void newPassword(Queue *q, int password, char *name, bool isPreferential) {

   WaitingLine *newUser = (WaitingLine*) malloc(sizeof(WaitingLine));

    if (newUser == NULL) 
        printf("Erro na memória!");
        
    

    newUser -> password = password;
    strcpy(newUser -> name, name);
    newUser -> next = NULL;
    newUser -> isPreferential = isPreferential;

    if(empty(q)) {
        q -> first = newUser;
        q -> end = newUser;

    } else{

        q -> end -> next = newUser;
        q -> end = newUser;
    }

    printf("Senha %03d - %s entrou na fila\n", password, name);
}


void getTicket(Queue *q, char *name) {
    printf("\n");
    printf("╔══════════════════════════════╗\n");
    printf("║        SENHA GERADA          ║\n");
    printf("╠══════════════════════════════╣\n");

        if (isPreferential == true)
        {
    printf("║  Senha: P%03d                 ║\n", number);
        } else{
    printf("║  Senha: C%03d                  ║\n", number);
        }
    printf("║  Nome : %-20s ║\n", name);
    
    printf("╚══════════════════════════════╝\n");
}


void catchNextInQueue (Queue *q) {
 
    if (empty(q)) {
        printf("sem clientes na fila.\n");
        return;
    }

    WaitingLine *tmp = NULL;

    if (lastPreferential == false) {
        WaitingLine *atual = q -> first;
        WaitingLine *anterior = NULL;

        // procura o primeiro preferencial
        while (atual != NULL && atual->isPreferential == false) {
            anterior = atual;
            atual = atual->next;
        }

        // se encontrou um preferencial
        if (atual != NULL) {
            tmp = atual;

            // se o preferencial está no começo
            if (anterior == NULL) {
                q->first = atual->next;
            } else {
                anterior->next = atual->next;
            }

            // se removeu o último
            if (atual == q->end) {
                q->end = anterior;
            }
        }
    }

    // se não encontrou preferencial, pega o primeiro da fila
    if (tmp == NULL) {
        tmp = q->first;
        q->first = q->first->next;

        if (q->first == NULL) {
            q->end = NULL;
        }
    }

    printf("\n");
    printf("╔══════════════════════════════╗\n");
    printf("║        CHAMANDO SENHA        ║\n");
    printf("╠══════════════════════════════╣\n");

    if (tmp->isPreferential) {
        printf("║  Senha: P%03d                 ║\n", tmp->password);
        lastPreferential = true;
    } else {
        printf("║  Senha: C%03d                ║\n", tmp->password);
        lastPreferential = false;
    }

    printf("║  Nome : %-20s ║\n", tmp->name);
    printf("╚══════════════════════════════╝\n");

    q->TotalNumberCalls++;
    free(tmp);
}


void printQueue(Queue *q) {
    if (empty(q)) {
        printf("\n");
        printf("╔══════════════════════════════════════════════════════╗\n");
        printf("║                       FILA                           ║\n");
        printf("╠══════════════════════════════════════════════════════╣\n");
        printf("║              Sem clientes na fila.                   ║\n");
        printf("╚══════════════════════════════════════════════════════╝\n");
        return;
    }

   
    printf("\n");
printf("╔══════════════════╦══════════════════╗\n");
printf("║      COMUM       ║   PREFERENCIAL   ║\n");
printf("╠══════════════════╬══════════════════╣\n");

WaitingLine *left = q->first;
WaitingLine *right = q->first;

while (left != NULL || right != NULL)
{
    while (left != NULL && left->isPreferential)
        left = left->next;

    while (right != NULL && !right->isPreferential)
        right = right->next;

    if (left == NULL && right == NULL)
        break;

    printf("║ ");

    if (left != NULL) {
        printf("C%03d %-11s", left->password, left->name);
        left = left->next;
    } else {
        printf("%-16s", " ");
    }

    printf(" ║ ");

    if (right != NULL) {
        printf("P%03d %-11s", right->password, right->name);
        right = right->next;
    } else {
        printf("%-16s", " ");
    }

    printf(" ║\n");
}

printf("╚══════════════════╩══════════════════╝\n");



    
    printf("\nTotal de atendimentos ate agora: %d\n\n", q->TotalNumberCalls);
}


int addPassword() {
    number++;
    return number;
}


int main() {

    bool x = true;

    Queue commonLine;
    initQueue(&commonLine);


     do{
          int option;

          system("chcp 65001 > nul");
          system("cls");
                printf("\n");
            printf("╔══════════════════════════════╗\n");
            printf("║        SISTEMA DE FILA       ║\n");
            printf("╠══════════════════════════════╣\n");
            printf("║  [1] Inserir usuario         ║\n");
            printf("║  [2] Chamar senha            ║\n");
            printf("║  [3] Ver fila                ║\n");
            printf("║  [4] Sair                    ║\n");
            printf("╚══════════════════════════════╝\n");
            printf("Escolha uma opcao: ");
        
        scanf("%d", &option);
        int z = 0;

        switch (option) 
        {
            case 1:
                isPreferential = NULL;
                system("cls");

                       printf("\n");
                printf("╔══════════════════════════════╗\n");
                printf("║        TIPO DE SENHA         ║\n");
                printf("╠══════════════════════════════╣\n");
                printf("║  [1] Senha Comum             ║\n");
                printf("║  [2] Senha Preferencial      ║\n");
                printf("╚══════════════════════════════╝\n");
                printf("Escolha uma opcao: ");
                scanf("%d", &z);

                if (z == 1)
                {
                    isPreferential = false;


                } else {
                    isPreferential = true;
                }
                
                char name[11];
                printf("digite seu nome: ");
                    scanf("%s", name);
                newPassword(&commonLine, addPassword(), name, isPreferential);

                getTicket(&commonLine, name);

                printf("\nPressione ENTER para continuar...");
                    getchar();
                    getchar();

                isPreferential = NULL;
                break;
            case 2:
                
                catchNextInQueue(&commonLine);
                    printf("\nPressione ENTER para continuar...");
                    getchar();
                    getchar();

                break;
            case 3:
                
                printQueue(&commonLine);
                printf("\nPressione ENTER para continuar...");
                    getchar();
                    getchar();
                break;
            case 4:
                x = false;
                break;

            default:
                break;
        }
    } while (x == true);
       
    printQueue(&commonLine);
}