/**
 * @file fila.h
 * @brief Fila circular dinâmica de pedidos.
 */

#ifndef FILA_H
#define FILA_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @brief Um pedido feito por uma mesa.
 */
typedef struct {
    int mesa;
    int id_lanche;
} Pedido;

/**
 * @brief Tipo opaco da fila.
 */
typedef struct fila Fila;

/**
 * @brief Cria uma fila vazia.
 *
 * @param capacidade_inicial Tamanho inicial do vetor (se for 0, usa 1).
 * @return Ponteiro para a fila, ou NULL se o malloc falhar.
 */
Fila *fila_criar(size_t capacidade_inicial);

/**
 * @brief Libera a memória da fila.
 *
 * @param fila Fila a ser destruída (pode ser NULL).
 */
void fila_destruir(Fila *fila);

/**
 * @brief Verifica se a fila está vazia.
 *
 * @param fila Fila a ser consultada.
 * @return true se estiver vazia ou for NULL.
 */
bool fila_vazia(const Fila *fila);

/**
 * @brief Retorna quantos pedidos estão na fila.
 *
 * @param fila Fila a ser consultada.
 * @return Quantidade de pedidos, ou 0 se a fila for NULL.
 */
size_t fila_tamanho(const Fila *fila);

/**
 * @brief Coloca um pedido no fim da fila (dobra o vetor se precisar).
 *
 * @param fila Fila de destino.
 * @param pedido Pedido a inserir.
 * @return true se inseriu; false se a fila for NULL ou faltar memória.
 */
bool fila_enfileirar(Fila *fila, Pedido pedido);

/**
 * @brief Tira o primeiro pedido da fila.
 *
 * @param fila Fila de origem.
 * @param pedido Recebe o pedido removido.
 * @return true se removeu; false se a fila estiver vazia ou algum ponteiro for NULL.
 */
bool fila_desenfileirar(Fila *fila, Pedido *pedido);

/**
 * @brief Olha o primeiro pedido sem tirar da fila.
 *
 * @param fila Fila a ser consultada.
 * @param pedido Recebe uma cópia do pedido.
 * @return true se achou; false se estiver vazia ou algum ponteiro for NULL.
 */
bool fila_proximo(const Fila *fila, Pedido *pedido);

/**
 * @brief Pega o pedido de uma posição específica (0 é o primeiro).
 *
 * @param fila Fila a ser consultada.
 * @param posicao Índice lógico na fila.
 * @param pedido Recebe uma cópia do pedido.
 * @return true se a posição existir; false caso contrário.
 */
bool fila_obter(const Fila *fila, size_t posicao, Pedido *pedido);

#endif
