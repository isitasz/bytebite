#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lista.h"

static Item novo_item(int id, const char *nome, double preco) {
    Item item;

    item.id = id;
    strncpy(item.nome, nome, NOME_ITEM_MAX - 1);
    item.nome[NOME_ITEM_MAX - 1] = '\0';
    item.preco = preco;

    return item;
}

static void testar_lista_vazia(void) {
    Lista *lista = lista_criar();
    ListaIter *iter;
    Item item;

    assert(lista != NULL);
    assert(lista_vazia(lista));
    assert(lista_tamanho(lista) == 0);
    assert(!lista_remover_inicio(lista, &item));
    assert(!lista_remover_fim(lista, &item));

    // iterador de lista vazia já começa no fim
    iter = lista_iter_criar(lista);
    assert(iter != NULL);
    assert(lista_iter_fim(iter));
    assert(!lista_iter_obter(iter, &item));
    assert(!lista_iter_remover(iter, &item));

    lista_iter_destruir(iter);
    lista_destruir(lista);
}

static void testar_ponteiros_nulos(void) {
    Item item = novo_item(1, "A", 1.0);

    assert(lista_vazia(NULL));
    assert(lista_tamanho(NULL) == 0);
    assert(!lista_inserir_inicio(NULL, item));
    assert(!lista_inserir_fim(NULL, item));
    assert(!lista_remover_inicio(NULL, &item));
    assert(lista_iter_criar(NULL) == NULL);
    assert(lista_iter_fim(NULL));
    assert(!lista_iter_obter(NULL, &item));
    assert(!lista_iter_remover(NULL, &item));
    lista_iter_avancar(NULL);
    lista_iter_destruir(NULL);
    lista_destruir(NULL);

    // ponteiro de saída NULL
    Lista *lista = lista_criar();
    assert(lista_inserir_fim(lista, item));
    assert(!lista_remover_inicio(lista, NULL));
    assert(!lista_remover_fim(lista, NULL));
    assert(lista_tamanho(lista) == 1);
    lista_destruir(lista);
}

static void testar_extremidades(void) {
    Lista *lista = lista_criar();
    Item item;

    assert(lista_inserir_fim(lista, novo_item(2, "B", 2.0)));
    assert(lista_inserir_inicio(lista, novo_item(1, "A", 1.0)));
    assert(lista_inserir_fim(lista, novo_item(3, "C", 3.0)));
    assert(lista_tamanho(lista) == 3);

    assert(lista_remover_inicio(lista, &item));
    assert(item.id == 1);
    assert(strcmp(item.nome, "A") == 0);

    assert(lista_remover_fim(lista, &item));
    assert(item.id == 3);

    assert(lista_remover_fim(lista, &item));
    assert(item.id == 2);

    assert(lista_vazia(lista));

    lista_destruir(lista);
}

static void testar_percorrer(void) {
    Lista *lista = lista_criar();
    ListaIter *iter;
    Item item;
    int esperado = 1;

    for (int i = 1; i <= 5; i++) {
        assert(lista_inserir_fim(lista, novo_item(i, "X", i)));
    }

    iter = lista_iter_criar(lista);

    while (lista_iter_obter(iter, &item)) {
        assert(item.id == esperado);
        esperado++;
        lista_iter_avancar(iter);
    }

    assert(esperado == 6);
    assert(lista_iter_fim(iter));

    // avançar no fim não faz nada
    lista_iter_avancar(iter);
    assert(lista_iter_fim(iter));

    lista_iter_destruir(iter);
    lista_destruir(lista);
}

static void testar_remover_no_meio(void) {
    Lista *lista = lista_criar();
    ListaIter *iter;
    Item item;

    for (int i = 1; i <= 4; i++) {
        assert(lista_inserir_fim(lista, novo_item(i, "X", i)));
    }

    // remove o 2: o iterador vai para o 3
    iter = lista_iter_criar(lista);
    lista_iter_avancar(iter);
    assert(lista_iter_remover(iter, &item));
    assert(item.id == 2);
    assert(lista_iter_obter(iter, &item));
    assert(item.id == 3);

    // remove o 3 e o 4: o iterador chega no fim
    assert(lista_iter_remover(iter, &item));
    assert(lista_iter_remover(iter, &item));
    assert(item.id == 4);
    assert(lista_iter_fim(iter));
    assert(!lista_iter_remover(iter, &item));
    lista_iter_destruir(iter);

    // sobrou só o 1
    assert(lista_tamanho(lista) == 1);
    assert(lista_remover_inicio(lista, &item));
    assert(item.id == 1);

    lista_destruir(lista);
}

static void testar_esvaziar_com_iterador(void) {
    Lista *lista = lista_criar();
    ListaIter *iter;
    Item item;

    for (int i = 0; i < 100; i++) {
        assert(lista_inserir_fim(lista, novo_item(i, "X", i)));
    }

    iter = lista_iter_criar(lista);

    while (!lista_iter_fim(iter)) {
        assert(lista_iter_remover(iter, &item));
    }

    lista_iter_destruir(iter);

    assert(lista_vazia(lista));

    // a lista continua funcionando depois de esvaziar
    assert(lista_inserir_inicio(lista, novo_item(7, "Y", 7.0)));
    assert(lista_tamanho(lista) == 1);

    lista_destruir(lista);
}

int main(void) {
    testar_lista_vazia();
    testar_ponteiros_nulos();
    testar_extremidades();
    testar_percorrer();
    testar_remover_no_meio();
    testar_esvaziar_com_iterador();

    printf("todos os testes da lista passaram\n");
    return 0;
}
