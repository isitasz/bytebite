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
 * @brief Tipo opaco que representa a fila de pedidos.
 */
typedef struct fila Fila;


/**
 * @brief Cria uma fila de pedidos.
 *
 * @param capacidade_inicial Capacidade inicial do vetor, mínimo automático 1.
 *
 * @return Ponteiro para a fila criada, ou NULL em caso de falha.
 */
Fila *fila_criar(size_t capacidade_inicial);


/**
 * @brief Libera a memória ocupada pela fila.
 *
 * @param fila Fila a ser destruída.
 */
void fila_destruir(Fila *fila);


/**
 * @brief Verifica se a fila está vazia.
 *
 * @param fila Fila a ser consultada.
 *
 * @return true se a fila estiver vazia ou for NULL;
 * false caso contrário.
 */
bool fila_vazia(const Fila *fila);


/**
 * @brief Retorna a quantidade de pedidos armazenados.
 *
 * @param fila Fila a ser consultada.
 *
 * @return Número de pedidos armazenados ou zero se a fila for NULL.
 */
size_t fila_tamanho(const Fila *fila);


/**
 * @brief Insere um pedido no final da fila.
 *
 * A capacidade interna é aumentada automaticamente quando necessário.
 *
 * @param fila Fila na qual o pedido será inserido.
 * @param pedido Pedido a ser inserido.
 *
 * @return true se a inserção for realizada; false se a fila for NULL
 * ou ocorrer falha.
 */
bool fila_enfileirar(Fila *fila, Pedido pedido);


/**
 * @brief Remove o primeiro pedido da fila.
 *
 * @param fila Fila da qual o pedido será removido.
 * @param pedido Ponteiro que receberá o pedido removido.
 *
 * @return true se a remoção for realizada; false se a fila estiver
 * vazia, for NULL ou se o ponteiro de saída for NULL.
 */
bool fila_desenfileirar(Fila *fila, Pedido *pedido);


/**
 * @brief Consulta o primeiro pedido sem remover.
 *
 * @param fila Fila a ser consultada.
 * @param pedido Ponteiro que receberá uma cópia do primeiro pedido.
 *
 * @return true se a consulta for realizada; false se a fila estiver
 * vazia, for NULL ou se o ponteiro de saída for NULL.
 */
bool fila_proximo(const Fila *fila, Pedido *pedido);


/**
 * @brief Consulta um pedido a partir de sua posição.
 *
 * A posição zero corresponde ao primeiro pedido adicionado.
 *
 * @param fila Fila a ser consultada.
 * @param posicao Posição lógica do pedido.
 * @param pedido Ponteiro que receberá uma cópia do pedido.
 *
 * @return true se a posição existir e a consulta for realizada;
 * false caso contrário.
 */
bool fila_obter(const Fila *fila, size_t posicao, Pedido *pedido);

#endif
