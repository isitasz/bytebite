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

/** Lista duplamente encadeada circular com nó sentinela. */
typedef struct lista Lista;

/** Iterador para percorrer e remover itens da lista. */
typedef struct lista_iter ListaIter;

/** Cria uma lista vazia (retorna NULL se faltar memória). */
Lista *lista_criar(void);

/** Libera a lista e todos os nós. Os iteradores devem ser destruídos antes. */
void lista_destruir(Lista *lista);

/** Retorna true se a lista estiver vazia (ou for NULL). */
bool lista_vazia(const Lista *lista);

/** Retorna a quantidade de itens da lista (0 se for NULL). */
size_t lista_tamanho(const Lista *lista);

/** Insere uma cópia do item no início da lista. */
bool lista_inserir_inicio(Lista *lista, Item item);

/** Insere uma cópia do item no fim da lista. */
bool lista_inserir_fim(Lista *lista, Item item);

/** Remove o primeiro item da lista e copia para *item. */
bool lista_remover_inicio(Lista *lista, Item *item);

/** Remove o último item da lista e copia para *item. */
bool lista_remover_fim(Lista *lista, Item *item);

/**
 * Cria um iterador apontando para o primeiro item (ou para o fim, se vazia).
 * Enquanto estiver em uso, só altere a lista pelo próprio iterador.
 */
ListaIter *lista_iter_criar(Lista *lista);

/** Libera a memória do iterador sem alterar a lista. */
void lista_iter_destruir(ListaIter *iter);

/** Retorna true se o iterador já passou do último item (ou for NULL). */
bool lista_iter_fim(const ListaIter *iter);

/** Copia o item atual para *item sem remover da lista. */
bool lista_iter_obter(const ListaIter *iter, Item *item);

/** Avança o iterador para o próximo item. */
void lista_iter_avancar(ListaIter *iter);

/**
 * Remove o item atual e copia para *item.
 * O iterador passa a apontar para o próximo item (ou para o fim).
 */
bool lista_iter_remover(ListaIter *iter, Item *item);

#endif
