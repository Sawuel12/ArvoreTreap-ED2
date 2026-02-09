#include <stdlib.h>
#include <stdio.h>

typedef struct No {
    int valor;
    struct No* esquerda;
    struct No* direita;
} No;

No* criarNo(int valor) {
    No* novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }
    novoNo->valor = valor;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

No* inserir(No* no, int valor) {
    if (no == NULL) {
        return criarNo(valor);
    }

    if (valor < no->valor) {
        no->esquerda = inserir(no->esquerda, valor);
    }
    else {
        no->direita = inserir(no->direita, valor);
    }

    return no;
}

void imprimirEmOrdem(No* no) {
    if (no != NULL) {
        imprimirEmOrdem(no->esquerda);
        printf("%d ", no->valor);
        imprimirEmOrdem(no->direita);
    }
}

void liberarArvore(No* no) {
    if (no != NULL) {
        liberarArvore(no->esquerda);
        liberarArvore(no->direita);
        free(no);
    }
}

int contarNos(No* raiz) {
    if (raiz == NULL) {
        return 0;
    } 
    else {
        return 1 + contarNos(raiz->esquerda) + contarNos(raiz->direita);
    }
}

int alturaArvore(No* raiz) {
    if (raiz == NULL) {
        return 0;
    } else {
        int alturaEsquerda = alturaArvore(raiz->esquerda);
        int alturaDireita = alturaArvore(raiz->direita);

        if (alturaEsquerda > alturaDireita) {
            return 1 + alturaEsquerda;
        } else {
            return 1 + alturaDireita;
        }
    }
}

int main() {
    No* raiz = NULL;

    raiz = inserir(raiz, 10);
    inserir(raiz, 5);
    inserir(raiz, 15);
    inserir(raiz, 3);
    inserir(raiz, 7);
    inserir(raiz, 12);
    inserir(raiz, 18);

    printf("Arvore em ordem: ");
    imprimirEmOrdem(raiz);
    printf("\n");

    int total = contarNos(raiz);
    printf("Numero total de nos: %d\n", total);

    int altura = alturaArvore(raiz);
    printf("Altura da arvore: %d\n", altura); 

    liberarArvore(raiz);
    raiz = NULL;

    return 0;
}