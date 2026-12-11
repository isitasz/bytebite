/**
 * @file fila.c
 * @brief Implementação da fila circular dinâmica de pedidos.
 */

#include "fila.h"

#include <stdlib.h>
#include <string.h>

struct fila {
    Pedido *dados;
    size_t capacidade;
    size_t tamanho;
    size_t inicio;
};

// dobra a capacidade do vetor quando enche
static bool fila_crescer(Fila *fila) {
    size_t capacidade_antiga = fila->capacidade;
    size_t nova_capacidade = capacidade_antiga * 2;

    Pedido *novo_dados = realloc(fila->dados, nova_capacidade * sizeof(Pedido));
    if (novo_dados == NULL) {
        return false;
    }

    // se a fila deu a volta no vetor, joga a parte do começo pro espaço novo
    size_t fim = fila->inicio + fila->tamanho;
    if (fim > capacidade_antiga) {
        size_t qtd_inicio = fim - capacidade_antiga;
        memmove(novo_dados + capacidade_antiga, novo_dados, qtd_inicio * sizeof(Pedido));
    }

    fila->dados = novo_dados;
    fila->capacidade = nova_capacidade;

    return true;
}

Fila *fila_criar(size_t capacidade_inicial) {
    if (capacidade_inicial == 0) {
        capacidade_inicial = 1;
    }

    Fila *fila = malloc(sizeof(Fila));
    if (fila == NULL) {
        return NULL;
    }

    fila->dados = malloc(capacidade_inicial * sizeof(Pedido));
    if (fila->dados == NULL) {
        free(fila);
        return NULL;
    }

    fila->capacidade = capacidade_inicial;
    fila->tamanho = 0;
    fila->inicio = 0;

    return fila;
}

void fila_destruir(Fila *fila) {
    if (fila == NULL) {
        return;
    }

    free(fila->dados);
    free(fila);
}

bool fila_vazia(const Fila *fila) {
    return fila == NULL || fila->tamanho == 0;
}

size_t fila_tamanho(const Fila *fila) {
    if (fila == NULL) {
        return 0;
    }

    return fila->tamanho;
}

bool fila_enfileirar(Fila *fila, Pedido pedido) {
    if (fila == NULL) {
        return false;
    }

    if (fila->tamanho == fila->capacidade) {
        if (!fila_crescer(fila)) {
            return false;
        }
    }

    size_t fim = (fila->inicio + fila->tamanho) % fila->capacidade;

    fila->dados[fim] = pedido;
    fila->tamanho++;

    return true;
}

bool fila_desenfileirar(Fila *fila, Pedido *pedido) {
    if (fila == NULL || pedido == NULL || fila_vazia(fila)) {
        return false;
    }

    *pedido = fila->dados[fila->inicio];

    fila->inicio = (fila->inicio + 1) % fila->capacidade;
    fila->tamanho--;

    if (fila->tamanho == 0) {
        fila->inicio = 0;
    }

    return true;
}

bool fila_proximo(const Fila *fila, Pedido *pedido) {
    if (fila == NULL || pedido == NULL || fila_vazia(fila)) {
        return false;
    }

    *pedido = fila->dados[fila->inicio];

    return true;
}

bool fila_obter(const Fila *fila, size_t posicao, Pedido *pedido) {
    if (fila == NULL || pedido == NULL || posicao >= fila->tamanho) {
        return false;
    }

    size_t indice = (fila->inicio + posicao) % fila->capacidade;

    *pedido = fila->dados[indice];

    return true;
}

