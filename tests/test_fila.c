
#include <assert.h>
#include <stdio.h>
#include "fila.h"

static void testar_operacoes_basicas(void) {
    Fila *fila = fila_criar(3);
    Pedido pedido;

    assert(fila != NULL);
    assert(fila_vazia(fila));

    assert(fila_enfileirar(fila, (Pedido){1, 10}));
    assert(fila_enfileirar(fila, (Pedido){2, 20}));
    assert(fila_enfileirar(fila, (Pedido){3, 30}));

    assert(fila_tamanho(fila) == 3);

    assert(fila_proximo(fila, &pedido));
    assert(pedido.id_lanche == 10);

    assert(fila_desenfileirar(fila, &pedido));
    assert(pedido.mesa == 1);
    assert(pedido.id_lanche == 10);

    assert(fila_desenfileirar(fila, &pedido));
    assert(pedido.id_lanche == 20);

    assert(fila_desenfileirar(fila, &pedido));
    assert(pedido.id_lanche == 30);

    assert(fila_vazia(fila));
    assert(!fila_desenfileirar(fila, &pedido));

    fila_destruir(fila);
}

static void testar_acesso_por_posicao(void) {
    Fila *fila = fila_criar(3);
    Pedido pedido;

    assert(fila_enfileirar(fila, (Pedido){1, 10}));
    assert(fila_enfileirar(fila, (Pedido){2, 20}));

    assert(fila_obter(fila, 0, &pedido));
    assert(pedido.id_lanche == 10);

    assert(fila_obter(fila, 1, &pedido));
    assert(pedido.id_lanche == 20);

    assert(!fila_obter(fila, 2, &pedido));

    fila_destruir(fila);
}

static void testar_crescimento(void) {
    Fila *fila = fila_criar(3);
    Pedido pedido;
    int ids[] = {20, 30, 40, 50};

    assert(fila_enfileirar(fila, (Pedido){1, 10}));
    assert(fila_enfileirar(fila, (Pedido){2, 20}));
    assert(fila_enfileirar(fila, (Pedido){3, 30}));

    assert(fila_desenfileirar(fila, &pedido));
    assert(fila_enfileirar(fila, (Pedido){4, 40}));
 
    assert(fila_enfileirar(fila, (Pedido){5, 50}));

    assert(fila_tamanho(fila) == 4);

    for (size_t i = 0; i < 4; i++) {
        assert(fila_obter(fila, i, &pedido));
        assert(pedido.id_lanche == ids[i]);
    }

    fila_destruir(fila);
}

int main(void) {
    testar_operacoes_basicas();
    testar_acesso_por_posicao();
    testar_crescimento();

    printf("todos os testes passaram\n");
    return 0;
}

