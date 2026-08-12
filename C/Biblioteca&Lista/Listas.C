#include <stdio.h>
#include <stdlib.h>

//estrutura do nó
typedef struct No {
    int valor;
    struct No* prox;
} No;

//Função para criar novo nó
No* criarNo(int valor) {
    // CORRIGIDO: Trocado a vírgula (,) por ponto e vírgula (;)
    No* novo = (No*) malloc(sizeof(No));

    // CORRIGIDO: Trocado o sinal de atribuição (=) pelo de comparação (==)
    if (novo == NULL) {
        printf("Erro na Memória!\n");
        exit(1);
    }

    novo->valor = valor;
    novo->prox = NULL;

    return novo;
}

// Inserir no início
void inserirInicio(No** lista, int valor) {
    No* novo = criarNo(valor);

    novo->prox = *lista;
    *lista = novo;
}

// Inserir no fim
void inserirFim(No** lista, int valor) {
    No* novo = criarNo(valor);

    // Lista vazia
    if (*lista == NULL) {
        *lista = novo;
        return;
    }

    No* atual = *lista;

    while (atual->prox != NULL) {
        atual = atual->prox;
    }

    atual->prox = novo;
}

// Remover um valor
void remover(No** lista, int valor) {
    No* atual = *lista;
    No* anterior = NULL;

    while (atual != NULL && atual->valor != valor) {
        anterior = atual;
        atual = atual->prox;
    }

    // Valor não encontrado
    if (atual == NULL) {
        return;
    }

    // Remove o primeiro nó
    if (anterior == NULL) {
        *lista = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
}

// Imprimir lista
void imprimir(No* lista) {
    No* atual = lista;

    while (atual != NULL) {
        printf("%d -> ", atual->valor);
        atual = atual->prox;
    }

    printf("NULL\n");
}

// Liberar memória
void liberarLista(No* lista) {
    No* atual = lista;

    while (atual != NULL) {
        No* temp = atual;
        atual = atual->prox;
        free(temp);
    }
}

int main() {
    No* lista = NULL;

    inserirInicio(&lista, 10);
    inserirInicio(&lista, 5);
    inserirFim(&lista, 20);
    inserirFim(&lista, 30);

    printf("Lista:\n");
    imprimir(lista);

    remover(&lista, 20);

    printf("Após remover 20:\n");
    imprimir(lista);

    liberarLista(lista);

    return 0;
}
