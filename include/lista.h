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
 * @brief Tipo opaco que representa a lista de itens do cardápio.
 *
 * É uma lista duplamente encadeada, circular e com nó sentinela.
 */
typedef struct lista Lista;


/**
 * @brief Tipo opaco que representa um iterador da lista.
 *
 * O iterador aponta para um item da lista (o item atual) ou para o
 * fim, quando já passou do último item.
 */
typedef struct lista_iter ListaIter;


/**
 * @brief Cria uma lista vazia.
 *
 * @return Ponteiro para a lista criada, ou NULL em caso de falha.
 */
Lista *lista_criar(void);


/**
 * @brief Libera a memória ocupada pela lista e por todos os seus nós.
 *
 * Os iteradores da lista devem ser destruídos antes.
 *
 * @param lista Lista a ser destruída. Se for NULL, não faz nada.
 */
void lista_destruir(Lista *lista);


/**
 * @brief Verifica se a lista está vazia.
 *
 * @param lista Lista a ser consultada.
 *
 * @return true se a lista estiver vazia ou for NULL;
 * false caso contrário.
 */
bool lista_vazia(const Lista *lista);


/**
 * @brief Retorna a quantidade de itens da lista.
 *
 * @param lista Lista a ser consultada.
 *
 * @return Número de itens ou zero se a lista for NULL.
 */
size_t lista_tamanho(const Lista *lista);


/**
 * @brief Insere um item no início da lista.
 *
 * @param lista Lista na qual o item será inserido.
 * @param item Item a ser inserido (a lista guarda uma cópia).
 *
 * @return true se a inserção for realizada; false se a lista for NULL
 * ou a alocação falhar.
 */
bool lista_inserir_inicio(Lista *lista, Item item);


/**
 * @brief Insere um item no fim da lista.
 *
 * @param lista Lista na qual o item será inserido.
 * @param item Item a ser inserido (a lista guarda uma cópia).
 *
 * @return true se a inserção for realizada; false se a lista for NULL
 * ou a alocação falhar.
 */
bool lista_inserir_fim(Lista *lista, Item item);


/**
 * @brief Remove o primeiro item da lista.
 *
 * @param lista Lista da qual o item será removido.
 * @param item Ponteiro que receberá o item removido.
 *
 * @return true se a remoção for realizada; false se a lista estiver
 * vazia, for NULL ou se o ponteiro de saída for NULL.
 */
bool lista_remover_inicio(Lista *lista, Item *item);


/**
 * @brief Remove o último item da lista.
 *
 * @param lista Lista da qual o item será removido.
 * @param item Ponteiro que receberá o item removido.
 *
 * @return true se a remoção for realizada; false se a lista estiver
 * vazia, for NULL ou se o ponteiro de saída for NULL.
 */
bool lista_remover_fim(Lista *lista, Item *item);


/**
 * @brief Cria um iterador posicionado no primeiro item da lista.
 *
 * Se a lista estiver vazia, o iterador já começa no fim.
 * Enquanto o iterador estiver em uso, a lista só deve ser alterada
 * por meio dele.
 *
 * @param lista Lista a ser percorrida.
 *
 * @return Ponteiro para o iterador, ou NULL se a lista for NULL
 * ou a alocação falhar.
 */
ListaIter *lista_iter_criar(Lista *lista);


/**
 * @brief Libera a memória ocupada pelo iterador.
 *
 * A lista não é alterada.
 *
 * @param iter Iterador a ser destruído. Se for NULL, não faz nada.
 */
void lista_iter_destruir(ListaIter *iter);


/**
 * @brief Verifica se o iterador já passou do último item.
 *
 * @param iter Iterador a ser consultado.
 *
 * @return true se o iterador estiver no fim ou for NULL;
 * false caso contrário.
 */
bool lista_iter_fim(const ListaIter *iter);


/**
 * @brief Consulta o item atual sem remover.
 *
 * @param iter Iterador a ser consultado.
 * @param item Ponteiro que receberá uma cópia do item atual.
 *
 * @return true se a consulta for realizada; false se o iterador
 * estiver no fim, for NULL ou se o ponteiro de saída for NULL.
 */
bool lista_iter_obter(const ListaIter *iter, Item *item);


/**
 * @brief Avança o iterador para o próximo item.
 *
 * Não faz nada se o iterador for NULL ou já estiver no fim.
 *
 * @param iter Iterador a ser avançado.
 */
void lista_iter_avancar(ListaIter *iter);


/**
 * @brief Remove o item atual da lista.
 *
 * Depois da remoção, o iterador passa a apontar para o item seguinte
 * (ou para o fim, se o item removido era o último).
 *
 * @param iter Iterador posicionado no item a ser removido.
 * @param item Ponteiro que receberá o item removido.
 *
 * @return true se a remoção for realizada; false se o iterador
 * estiver no fim, for NULL ou se o ponteiro de saída for NULL.
 */
bool lista_iter_remover(ListaIter *iter, Item *item);

#endif
