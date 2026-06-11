#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// inicio da struct que tem o nome da via, status e o ponteiro para o proximo semaforo 
typedef struct Semaforo {
    char via[50];
    int status; // 1 = verde, 0 = vermelho
    struct Semaforo *proximo;
} Semaforo;

/* Cria um novo semáforo */
Semaforo* criarSemaforo(const char nome[]) {
    Semaforo *novo = (Semaforo*) malloc(sizeof(Semaforo));

    /* verifica se n tem memória e encerra se n tem */
    if (novo == NULL) {
        printf("Erro de memoria!\n");
        exit(1);
    }

    strcpy(novo->via, nome);   /* copiando nome da via*/
    novo->status = 0;
    novo->proximo = NULL;

    return novo;
}

/* Insere uma via na lista circular */
void inserirVia(Semaforo **inicio, const char nome[]) {

    Semaforo *novo = criarSemaforo(nome);

    if (*inicio == NULL) {
        *inicio = novo;
        novo->proximo = novo; // aponta para si mesmo
        return;
    }

    Semaforo *aux = *inicio;

    while (aux->proximo != *inicio)
        aux = aux->proximo;

    aux->proximo = novo;
    novo->proximo = *inicio;
}

/* Avança para o próximo semáforo */
Semaforo* avancarSemaforo(Semaforo *atual) {

    atual->status = 0;
    atual->proximo->status = 1;

    return atual->proximo;
}

/* Mostra qual via está liberada */
void mostrarViaLiberada(Semaforo *atual) {

    printf("\n=================================\n");
    printf(" CONTROLE DE TRAFEGO - ROTATORIA SANTA MARIA-RS\n");
    printf("=================================\n");

    printf("\nVia liberada: %s\n", atual->via);
}

int main() {

    Semaforo *rotatoria = NULL;

    /* Criação das 4 vias  DE SANTA MARIA*/
    inserirVia(&rotatoria, "Avenida Principal");
    inserirVia(&rotatoria, "Rua Lateral Norte");
    inserirVia(&rotatoria, "Rua Lateral Sul");
    inserirVia(&rotatoria, "Avenida Tenis Club");

    /* Primeiro semáforo inicia verde */
    Semaforo *verdeAtual = rotatoria;
    verdeAtual->status = 1;

    printf("Sistema iniciado.\n");
    printf("Pressione ENTER para iniciar...");
    getchar();

    while (1) {
      
        mostrarViaLiberada(verdeAtual);

        printf("\nPressione ENTER para liberar a proxima via...");
        getchar();

        verdeAtual = avancarSemaforo(verdeAtual);
    }

    return 0;
}
