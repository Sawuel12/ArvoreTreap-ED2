#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Estrutura básica do nó 
typedef struct NoTreap {
    int chave;
    int prioridade;
    struct NoTreap* esquerda;
    struct NoTreap* direita;
} NoTreap;

// Função para inserir um nó raiz
NoTreap* criarNo(int chave) {
    NoTreap* novoNo = (NoTreap*)malloc(sizeof(NoTreap));
    novoNo->chave = chave;
    novoNo->prioridade = rand() % 101; // Atribui uma prioridade aleatória de 0 a 100
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

// Rotação para a direita
NoTreap* rotacaoDireita(NoTreap* y) {
    NoTreap* x = y->esquerda;
    NoTreap* T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    return x;
}

// Rotação para a esquerda
NoTreap* rotacaoEsquerda(NoTreap* x) {
    NoTreap* y = x->direita;
    NoTreap* T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    return y;
}

// Insere um novo nó na Treap, a partir do nó raiz
NoTreap* inserir(NoTreap* raiz, int chave) {
    if (raiz == NULL) {
        return criarNo(chave);
    }

    if (chave < raiz->chave) {
        raiz->esquerda = inserir(raiz->esquerda, chave);
        if (raiz->esquerda->prioridade > raiz->prioridade) { // Rotaciona a árvore de acordo com as prioridades do nó
            raiz = rotacaoDireita(raiz);
        }
    } else {
        raiz->direita = inserir(raiz->direita, chave);
        if (raiz->direita->prioridade > raiz->prioridade) { // Rotaciona a árvore de acordo com as prioridades do nó
            raiz = rotacaoEsquerda(raiz);
        }
    }
    return raiz;
}

// Função para visualizar a Treap ordenada
void imprimirTreapVisualmente(NoTreap* raiz, int nivel) {
    if (raiz == NULL) {
        return;
    }

    // Imprime a subárvore direita primeiro
    imprimirTreapVisualmente(raiz->direita, nivel + 1);

    // Imprime o nó atual 
    for (int i = 0; i < nivel; i++) printf("               "); // 15 espaços por nível
    printf("Chave:%d,Prioridade:%d\n", raiz->chave, raiz->prioridade);

    // Imprime a subárvore esquerda
    imprimirTreapVisualmente(raiz->esquerda, nivel + 1);
}

// Codigo principal onde as funções são chamadas
int main() {
    srand(time(NULL)); // Prioridades aleatórias
    NoTreap* raiz = NULL;

    // Inserção de dados na árvore
    raiz = inserir(raiz, 50);
    raiz = inserir(raiz, 30);
    raiz = inserir(raiz, 20);
    raiz = inserir(raiz, 40);
    raiz = inserir(raiz, 70);
    raiz = inserir(raiz, 60);
    raiz = inserir(raiz, 80);

    printf("\nVisualizacao da Treap:\n");
    imprimirTreapVisualmente(raiz, 0); // Chama a função de visualização

    return 0;
}