#ifndef FILA_H
#define FILA_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
	int mesa;
	int id_lanche;
} Pedido;

typedef struct fila Fila;

Fila *fila_criar(size_t capacidade_i);
void fila_destruir(Fila *fila);
bool fila_vazia(const Fila *fila);
size_t fila_tamanho(const Fila *fila);
bool fila_enfileirar(Fila *fila, Pedido pedido);
bool fila_desenfileirar(Fila *fila, Pedido *pedido);
bool fila_proximo(const Fila *fila, Pedido *pedido);
bool fila_obter(const Fila *fila, size_t posicao, Pedido *pedido);

#endif
