#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lista.h"

static Lanche lanche(int id, const char *nome, double preco) {
    Lanche l;

    l.id = id;
    strncpy(l.nome, nome, TAM_NOME - 1);
    l.nome[TAM_NOME - 1] = '\0';
    l.preco = preco;

    return l;
}

// confere a ordem indo e voltando
static void conferir_ordem(const Lista *lista, const int *ids, size_t n) {
    ListaIterador it;
    Lanche l;
    size_t i = 0;

    assert(lista_tamanho(lista) == n);

    for (it = lista_primeiro(lista); lista_iter_valido(it); lista_iter_avancar(&it)) {
        assert(i < n);
        assert(lista_iter_obter(it, &l));
        assert(l.id == ids[i]);
        i++;
    }
    assert(i == n);

    for (it = lista_ultimo(lista); lista_iter_valido(it); lista_iter_retroceder(&it)) {
        assert(i > 0);
        i--;
        assert(lista_iter_obter(it, &l));
        assert(l.id == ids[i]);
    }
    assert(i == 0);
}

static void testar_lista_vazia(void) {
    Lista *lista = lista_criar();
    Lanche l;

    assert(lista != NULL);
    assert(lista_vazia(lista));
    assert(lista_tamanho(lista) == 0);
    assert(!lista_remover_inicio(lista, &l));
    assert(!lista_remover_fim(lista, &l));
    assert(!lista_iter_valido(lista_primeiro(lista)));
    assert(!lista_iter_valido(lista_ultimo(lista)));

    lista_destruir(lista);
}

static void testar_parametros_nulos(void) {
    Lanche l = lanche(1, "X", 1.0);
    ListaIterador it = lista_primeiro(NULL);

    assert(lista_vazia(NULL));
    assert(lista_tamanho(NULL) == 0);
    assert(!lista_inserir_inicio(NULL, l));
    assert(!lista_inserir_fim(NULL, l));
    assert(!lista_remover_inicio(NULL, &l));
    assert(!lista_iter_valido(it));
    assert(!lista_iter_obter(it, &l));
    lista_iter_avancar(&it);
    lista_iter_avancar(NULL);
    assert(!lista_remover_em(NULL, &it, &l));
    lista_destruir(NULL);
}

static void testar_extremidades(void) {
    Lista *lista = lista_criar();
    Lanche l;

    assert(lista_inserir_fim(lista, lanche(2, "B", 2.0)));
    assert(lista_inserir_inicio(lista, lanche(1, "A", 1.0)));
    assert(lista_inserir_fim(lista, lanche(3, "C", 3.0)));

    int ids[] = {1, 2, 3};
    conferir_ordem(lista, ids, 3);

    assert(lista_remover_inicio(lista, &l));
    assert(l.id == 1);
    assert(strcmp(l.nome, "A") == 0);

    assert(lista_remover_fim(lista, &l));
    assert(l.id == 3);

    assert(lista_remover_fim(lista, NULL));
    assert(lista_vazia(lista));

    lista_destruir(lista);
}

static void testar_iterador_alterar(void) {
    Lista *lista = lista_criar();
    ListaIterador it;
    Lanche l;

    assert(lista_inserir_fim(lista, lanche(1, "A", 1.0)));
    assert(lista_inserir_fim(lista, lanche(2, "B", 2.0)));

    it = lista_primeiro(lista);
    lista_iter_avancar(&it);
    assert(lista_iter_alterar(it, lanche(2, "B novo", 9.5)));

    assert(lista_iter_obter(lista_ultimo(lista), &l));
    assert(strcmp(l.nome, "B novo") == 0);
    assert(l.preco == 9.5);

    lista_iter_avancar(&it);
    assert(!lista_iter_valido(it));
    assert(!lista_iter_alterar(it, l));

    lista_destruir(lista);
}

static void testar_remover_no_meio(void) {
    Lista *lista = lista_criar();
    ListaIterador it;
    Lanche l;

    for (int i = 1; i <= 4; i++) {
        assert(lista_inserir_fim(lista, lanche(i, "L", i)));
    }

    it = lista_primeiro(lista);
    lista_iter_avancar(&it);
    assert(lista_remover_em(lista, &it, &l));
    assert(l.id == 2);
    assert(lista_iter_obter(it, &l));
    assert(l.id == 3);

    int ids[] = {1, 3, 4};
    conferir_ordem(lista, ids, 3);

    it = lista_ultimo(lista);
    assert(lista_remover_em(lista, &it, &l));
    assert(l.id == 4);
    assert(!lista_iter_valido(it));
    assert(!lista_remover_em(lista, &it, &l));

    lista_destruir(lista);
}

static void testar_inserir_antes(void) {
    Lista *lista = lista_criar();
    Lista *outra = lista_criar();
    ListaIterador it;

    assert(lista_inserir_fim(lista, lanche(1, "A", 1.0)));
    assert(lista_inserir_fim(lista, lanche(3, "C", 3.0)));

    it = lista_ultimo(lista);
    assert(lista_inserir_antes(lista, it, lanche(2, "B", 2.0)));

    it = lista_primeiro(lista);
    assert(lista_inserir_antes(lista, it, lanche(0, "Z", 0.5)));

    // iterador no sentinela -> insere no fim
    it = lista_ultimo(lista);
    lista_iter_avancar(&it);
    assert(lista_inserir_antes(lista, it, lanche(4, "D", 4.0)));

    int ids[] = {0, 1, 2, 3, 4};
    conferir_ordem(lista, ids, 5);

    // iterador de outra lista não pode
    assert(!lista_inserir_antes(outra, lista_primeiro(lista), lanche(9, "X", 1.0)));
    it = lista_primeiro(lista);
    assert(!lista_remover_em(outra, &it, NULL));

    lista_destruir(outra);
    lista_destruir(lista);
}

static void testar_esvaziar_por_iterador(void) {
    Lista *lista = lista_criar();

    for (int i = 0; i < 100; i++) {
        assert(lista_inserir_fim(lista, lanche(i, "L", i)));
    }

    ListaIterador it = lista_primeiro(lista);
    while (lista_iter_valido(it)) {
        assert(lista_remover_em(lista, &it, NULL));
    }

    assert(lista_vazia(lista));
    assert(lista_inserir_inicio(lista, lanche(7, "Depois", 7.0)));
    assert(lista_tamanho(lista) == 1);

    lista_destruir(lista);
}

int main(void) {
    testar_lista_vazia();
    testar_parametros_nulos();
    testar_extremidades();
    testar_iterador_alterar();
    testar_remover_no_meio();
    testar_inserir_antes();
    testar_esvaziar_por_iterador();

    printf("todos os testes da lista passaram\n");
    return 0;
}
