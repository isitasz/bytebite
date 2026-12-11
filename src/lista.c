/**
 * @file lista.c
 * @brief Implementação da lista duplamente encadeada circular com sentinela.
 *
 * O sentinela não guarda lanche nenhum, ele só serve de "marcador".
 * sentinela.prox é o primeiro elemento e sentinela.ant é o último.
 * Quando a lista está vazia os dois apontam pro próprio sentinela,
 * então não precisa tratar NULL na hora de inserir ou remover.
 */

#include "lista.h"

#include <stdlib.h>

struct lista_no {
    Lanche dado;
    struct lista_no *ant;
    struct lista_no *prox;
};

struct lista {
    ListaNo sentinela;
    size_t tamanho;
};

// cria um nó novo e coloca ele entre ant e prox
static bool inserir_entre(Lista *lista, ListaNo *ant, ListaNo *prox, Lanche lanche) {
    ListaNo *novo = malloc(sizeof(ListaNo));

    if (novo == NULL) {
        return false;
    }

    novo->dado = lanche;
    novo->ant = ant;
    novo->prox = prox;
    ant->prox = novo;
    prox->ant = novo;
    lista->tamanho++;

    return true;
}

// tira o nó da lista e libera (nunca chamar com o sentinela)
static void remover_no(Lista *lista, ListaNo *no, Lanche *lanche) {
    if (lanche != NULL) {
        *lanche = no->dado;
    }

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

    ListaNo *no = lista->sentinela.prox;

    while (no != &lista->sentinela) {
        ListaNo *prox = no->prox;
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

bool lista_inserir_inicio(Lista *lista, Lanche lanche) {
    if (lista == NULL) {
        return false;
    }

    return inserir_entre(lista, &lista->sentinela, lista->sentinela.prox, lanche);
}

bool lista_inserir_fim(Lista *lista, Lanche lanche) {
    if (lista == NULL) {
        return false;
    }

    return inserir_entre(lista, lista->sentinela.ant, &lista->sentinela, lanche);
}

bool lista_remover_inicio(Lista *lista, Lanche *lanche) {
    if (lista_vazia(lista)) {
        return false;
    }

    remover_no(lista, lista->sentinela.prox, lanche);
    return true;
}

bool lista_remover_fim(Lista *lista, Lanche *lanche) {
    if (lista_vazia(lista)) {
        return false;
    }

    remover_no(lista, lista->sentinela.ant, lanche);
    return true;
}

ListaIterador lista_primeiro(const Lista *lista) {
    ListaIterador it = { lista, NULL };

    if (lista != NULL) {
        it.atual = lista->sentinela.prox;
    }

    return it;
}

ListaIterador lista_ultimo(const Lista *lista) {
    ListaIterador it = { lista, NULL };

    if (lista != NULL) {
        it.atual = lista->sentinela.ant;
    }

    return it;
}

bool lista_iter_valido(ListaIterador it) {
    // se chegou no sentinela, acabou a lista
    return it.lista != NULL && it.atual != NULL && it.atual != &it.lista->sentinela;
}

void lista_iter_avancar(ListaIterador *it) {
    if (it != NULL && it->atual != NULL) {
        it->atual = it->atual->prox;
    }
}

void lista_iter_retroceder(ListaIterador *it) {
    if (it != NULL && it->atual != NULL) {
        it->atual = it->atual->ant;
    }
}

bool lista_iter_obter(ListaIterador it, Lanche *lanche) {
    if (!lista_iter_valido(it) || lanche == NULL) {
        return false;
    }

    *lanche = it.atual->dado;
    return true;
}

bool lista_iter_alterar(ListaIterador it, Lanche lanche) {
    if (!lista_iter_valido(it)) {
        return false;
    }

    it.atual->dado = lanche;
    return true;
}

bool lista_inserir_antes(Lista *lista, ListaIterador it, Lanche lanche) {
    // o iterador tem que ser dessa lista
    if (lista == NULL || it.lista != lista || it.atual == NULL) {
        return false;
    }

    // se it estiver no sentinela, o novo vai pro fim
    return inserir_entre(lista, it.atual->ant, it.atual, lanche);
}

bool lista_remover_em(Lista *lista, ListaIterador *it, Lanche *lanche) {
    if (lista == NULL || it == NULL || it->lista != lista || !lista_iter_valido(*it)) {
        return false;
    }

    // guarda o próximo antes de liberar o nó
    ListaNo *prox = it->atual->prox;

    remover_no(lista, it->atual, lanche);
    it->atual = prox;

    return true;
}
