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

/**
 * @brief Tipo opaco da fila de pedidos.
 */
typedef struct fila Fila;

/**
 * @brief Cria uma fila de pedidos.
 *
 * Se capacidade_inicial for 0, usa 1 por padrão.
 * @param capacidade_inicial Quantidade inicial de posições alocadas na fila.
 * @return Ponteiro para a nova fila, ou NULL se faltar memória.
 */
Fila *fila_criar(size_t capacidade_inicial);

/**
 * @brief Libera a memória ocupada pela fila.
 * @param fila Fila a ser destruída.
 */
void fila_destruir(Fila *fila);

/**
 * @brief Verifica se a fila está vazia.
 * @param fila Fila consultada.
 * @return true se a fila estiver vazia ou for NULL; false caso contrário.
 */
bool fila_vazia(const Fila *fila);

/**
 * @brief Retorna a quantidade de pedidos na fila.
 * @param fila Fila consultada.
 * @return Quantidade de pedidos armazenados, ou 0 se fila for NULL.
 */
size_t fila_tamanho(const Fila *fila);

/**
 * @brief Insere um pedido no final da fila, aumentando a capacidade se precisar.
 * @param fila Fila de destino.
 * @param pedido Pedido a ser enfileirado.
 * @return true se inseriu com sucesso; false se fila for NULL ou falhar a alocação.
 */
bool fila_enfileirar(Fila *fila, Pedido pedido);

/**
 * @brief Remove o primeiro pedido da fila e copia para *pedido.
 * @param fila Fila de origem.
 * @param pedido Ponteiro onde o pedido removido será copiado.
 * @return true se removeu com sucesso; false se a fila estiver vazia ou algum ponteiro for NULL.
 */
bool fila_desenfileirar(Fila *fila, Pedido *pedido);

/**
 * @brief Consulta o primeiro pedido sem remover da fila.
 * @param fila Fila consultada.
 * @param pedido Ponteiro onde o pedido será copiado.
 * @return true se consultou com sucesso; false se a fila estiver vazia ou algum ponteiro for NULL.
 */
bool fila_proximo(const Fila *fila, Pedido *pedido);

/**
 * @brief Consulta o pedido na posição informada (0 = primeiro da fila).
 * @param fila Fila consultada.
 * @param posicao Índice lógico do pedido a partir do início da fila.
 * @param pedido Ponteiro onde o pedido será copiado.
 * @return true se a posição existir e for copiada; false se a posição não existir ou algum ponteiro for NULL.
 */
bool fila_obter(const Fila *fila, size_t posicao, Pedido *pedido);

#endif

