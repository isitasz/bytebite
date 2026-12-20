/**
 * @file lista.h
 * @brief Lista duplamente encadeada circular com sentinela (cardápio).
 */

#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>
#include <stddef.h>

#define NOME_ITEM_MAX 40

/**
 * @brief Representa um item do cardápio da lanchonete.
 */
typedef struct {
  int id;
  char nome[NOME_ITEM_MAX];
  double preco;
} Item;

/**
 * @brief Lista duplamente encadeada circular com nó sentinela.
 */
typedef struct lista Lista;

/**
 * @brief Iterador para percorrer e remover itens da lista.
 */
typedef struct lista_iter ListaIter;

/**
 * @brief Cria uma lista vazia.
 * @return Ponteiro para a nova lista, ou NULL se faltar memória.
 */
Lista *lista_criar(void);

/**
 * @brief Libera a lista e todos os nós. Os iteradores devem ser destruídos antes.
 * @param lista Lista a ser destruída.
 */
void lista_destruir(Lista *lista);

/**
 * @brief Verifica se a lista está vazia.
 * @param lista Lista consultada.
 * @return true se a lista estiver vazia ou for NULL; false caso contrário.
 */
bool lista_vazia(const Lista *lista);

/**
 * @brief Retorna a quantidade de itens da lista.
 * @param lista Lista consultada.
 * @return Quantidade de itens armazenados, ou 0 se lista for NULL.
 */
size_t lista_tamanho(const Lista *lista);

/**
 * @brief Insere uma cópia do item no início da lista.
 * @param lista Lista de destino.
 * @param item Item a ser inserido.
 * @return true se inseriu com sucesso; false se lista for NULL ou faltar memória.
 */
bool lista_inserir_inicio(Lista *lista, Item item);

/**
 * @brief Insere uma cópia do item no fim da lista.
 * @param lista Lista de destino.
 * @param item Item a ser inserido.
 * @return true se inseriu com sucesso; false se lista for NULL ou faltar memória.
 */
bool lista_inserir_fim(Lista *lista, Item item);

/**
 * @brief Remove o primeiro item da lista e copia para *item.
 * @param lista Lista de origem.
 * @param item Ponteiro onde o item removido será copiado.
 * @return true se removeu com sucesso; false se a lista estiver vazia ou algum ponteiro for NULL.
 */
bool lista_remover_inicio(Lista *lista, Item *item);

/**
 * @brief Remove o último item da lista e copia para *item.
 * @param lista Lista de origem.
 * @param item Ponteiro onde o item removido será copiado.
 * @return true se removeu com sucesso; false se a lista estiver vazia ou algum ponteiro for NULL.
 */
bool lista_remover_fim(Lista *lista, Item *item);

/**
 * @brief Cria um iterador apontando para o primeiro item (ou para o fim, se vazia).
 *
 * Enquanto estiver em uso, só altere a lista pelo próprio iterador.
 * @param lista Lista a ser percorrida.
 * @return Ponteiro para o novo iterador, ou NULL se lista for NULL ou faltar memória.
 */
ListaIter *lista_iter_criar(Lista *lista);

/**
 * @brief Libera a memória do iterador sem alterar a lista.
 * @param iter Iterador a ser destruído.
 */
void lista_iter_destruir(ListaIter *iter);

/**
 * @brief Verifica se o iterador já passou do último item.
 * @param iter Iterador consultado.
 * @return true se o iterador estiver no fim ou for NULL; false caso contrário.
 */
bool lista_iter_fim(const ListaIter *iter);

/**
 * @brief Copia o item atual para *item sem remover da lista.
 * @param iter Iterador posicionado no item desejado.
 * @param item Ponteiro onde o item será copiado.
 * @return true se obteve o item; false se o iterador estiver no fim ou algum ponteiro for NULL.
 */
bool lista_iter_obter(const ListaIter *iter, Item *item);

/**
 * @brief Avança o iterador para o próximo item.
 * @param iter Iterador a ser avançado.
 */
void lista_iter_avancar(ListaIter *iter);

/**
 * @brief Remove o item atual e copia para *item.
 *
 * O iterador passa a apontar para o próximo item (ou para o fim).
 * @param iter Iterador posicionado no item a ser removido.
 * @param item Ponteiro onde o item removido será copiado.
 * @return true se removeu com sucesso; false se o iterador estiver no fim ou algum ponteiro for NULL.
 */
bool lista_iter_remover(ListaIter *iter, Item *item);

#endif

