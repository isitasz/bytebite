/**
 * @file fila.h
 * @brief Fila circular dinâmica de pedidos.
 */

#ifndef FILA_H
#define FILA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Representa um pedido realizado na lanchonete.
 */
typedef struct {
  int mesa;
  int id_lanche;
} Pedido;

/** Tipo opaco da fila de pedidos. */
typedef struct fila Fila;

/**
 * Cria uma fila de pedidos.
 * Se capacidade_inicial for 0, usa 1 por padrão. Retorna NULL se faltar
 * memória.
 */
Fila *fila_criar(size_t capacidade_inicial);

/** Libera a memória ocupada pela fila. */
void fila_destruir(Fila *fila);

/** Retorna true se a fila estiver vazia (ou for NULL). */
bool fila_vazia(const Fila *fila);

/** Retorna a quantidade de pedidos na fila (0 se for NULL). */
size_t fila_tamanho(const Fila *fila);

/**
 * Insere um pedido no final da fila, aumentando a capacidade se precisar.
 * Retorna false se fila for NULL ou falhar a alocação.
 */
bool fila_enfileirar(Fila *fila, Pedido pedido);

/**
 * Remove o primeiro pedido da fila e copia para *pedido.
 * Retorna false se a fila estiver vazia ou algum ponteiro for NULL.
 */
bool fila_desenfileirar(Fila *fila, Pedido *pedido);

/** Consulta o primeiro pedido sem remover da fila. */
bool fila_proximo(const Fila *fila, Pedido *pedido);

/**
 * Consulta o pedido na posição informada (0 = primeiro da fila).
 * Retorna false se a posição não existir.
 */
bool fila_obter(const Fila *fila, size_t posicao, Pedido *pedido);

#endif
