/**
 * @file lista.c
 * @brief Implementação da lista duplamente encadeada circular com sentinela.
 *
 * O sentinela não guarda item nenhum, ele só serve de "marcador".
 * sentinela.prox é o primeiro item e sentinela.ant é o último.
 * Quando a lista está vazia os dois apontam pro próprio sentinela,
 * então não precisa tratar NULL na hora de inserir ou remover.
 */

#include "lista.h"

#include <stdlib.h>

typedef struct no {
    Item item;
    struct no *ant;
    struct no *prox;
} No;

struct lista {
    No sentinela;
    size_t tamanho;
};

// o iterador está "no fim" quando atual é o sentinela
struct lista_iter {
    Lista *lista;
    No *atual;
};

// cria um nó novo e coloca ele entre ant e prox
static bool inserir_entre(Lista *lista, No *ant, No *prox, Item item) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        return false;
    }

    novo->item = item;
    novo->ant = ant;
    novo->prox = prox;
    ant->prox = novo;
    prox->ant = novo;
    lista->tamanho++;

    return true;
}

// tira o nó da lista, copia o item e libera (nunca chamar com o sentinela)
static void remover_no(Lista *lista, No *no, Item *item) {
    *item = no->item;

    no->ant->prox = no->prox;
    no->prox->ant = no->ant;
    free(no);
    lista->tamanho--;
}

Lista *lista_criar(void) {
    Lista *lista = malloc(sizeof(Lista));

    if (lista == NULL) {
        return NULL;
    }

    lista->sentinela.ant = &lista->sentinela;
    lista->sentinela.prox = &lista->sentinela;
    lista->tamanho = 0;

    return lista;
}

void lista_destruir(Lista *lista) {
    if (lista == NULL) {
        return;
    }

    No *no = lista->sentinela.prox;

    while (no != &lista->sentinela) {
        No *prox = no->prox;
        free(no);
        no = prox;
    }

    free(lista);
}

bool lista_vazia(const Lista *lista) {
    return lista == NULL || lista->tamanho == 0;
}

size_t lista_tamanho(const Lista *lista) {
    if (lista == NULL) {
        return 0;
    }

    return lista->tamanho;
}

bool lista_inserir_inicio(Lista *lista, Item item) {
    if (lista == NULL) {
        return false;
    }

    return inserir_entre(lista, &lista->sentinela, lista->sentinela.prox, item);
}

bool lista_inserir_fim(Lista *lista, Item item) {
    if (lista == NULL) {
        return false;
    }

    return inserir_entre(lista, lista->sentinela.ant, &lista->sentinela, item);
}

bool lista_remover_inicio(Lista *lista, Item *item) {
    if (lista_vazia(lista) || item == NULL) {
        return false;
    }

    remover_no(lista, lista->sentinela.prox, item);
    return true;
}

bool lista_remover_fim(Lista *lista, Item *item) {
    if (lista_vazia(lista) || item == NULL) {
        return false;
    }

    remover_no(lista, lista->sentinela.ant, item);
    return true;
}

ListaIter *lista_iter_criar(Lista *lista) {
    if (lista == NULL) {
        return NULL;
    }

    ListaIter *iter = malloc(sizeof(ListaIter));

    if (iter == NULL) {
        return NULL;
    }

    // se a lista estiver vazia, prox é o próprio sentinela (já começa no fim)
    iter->lista = lista;
    iter->atual = lista->sentinela.prox;

    return iter;
}

void lista_iter_destruir(ListaIter *iter) {
    free(iter);
}

bool lista_iter_fim(const ListaIter *iter) {
    return iter == NULL || iter->atual == &iter->lista->sentinela;
}

bool lista_iter_obter(const ListaIter *iter, Item *item) {
    if (lista_iter_fim(iter) || item == NULL) {
        return false;
    }

    *item = iter->atual->item;
    return true;
}

void lista_iter_avancar(ListaIter *iter) {
    if (!lista_iter_fim(iter)) {
        iter->atual = iter->atual->prox;
    }
}

bool lista_iter_remover(ListaIter *iter, Item *item) {
    if (lista_iter_fim(iter) || item == NULL) {
        return false;
    }

    // guarda o próximo antes de liberar o nó
    No *prox = iter->atual->prox;

    remover_no(iter->lista, iter->atual, item);
    iter->atual = prox;

    return true;
}
