/**
 * @file lista.h
 * @brief Lista duplamente encadeada circular com nó sentinela (cardápio).
 *
 * Inserção e remoção nas pontas são feitas direto pela lista.
 * Para mexer no meio (editar, excluir, inserir) usa-se um iterador.
 */

#ifndef LISTA_H
#define LISTA_H

#include <stdbool.h>
#include <stddef.h>

#define TAM_NOME 50

/**
 * @brief Um lanche do cardápio.
 */
typedef struct {
    int id;
    char nome[TAM_NOME];
    double preco;
} Lanche;

/**
 * @brief Tipo opaco da lista.
 */
typedef struct lista Lista;

/**
 * @brief Tipo opaco do nó (os campos ficam só no lista.c).
 */
typedef struct lista_no ListaNo;

/**
 * @brief Iterador para percorrer a lista.
 *
 * Fica inválido quando chega no sentinela, ou seja,
 * quando passa do último ou do primeiro elemento.
 * Só deve ser usado pelas funções lista_iter_*.
 */
typedef struct {
    const Lista *lista;
    ListaNo *atual;
} ListaIterador;

/**
 * @brief Cria uma lista vazia.
 *
 * @return Ponteiro para a lista ou NULL se o malloc falhar.
 */
Lista *lista_criar(void);

/**
 * @brief Libera todos os nós e a lista.
 *
 * @param lista Lista a ser destruída (pode ser NULL).
 */
void lista_destruir(Lista *lista);

/**
 * @brief Verifica se a lista está vazia.
 *
 * @param lista Lista a ser consultada.
 *
 * @return true se estiver vazia ou for NULL.
 */
bool lista_vazia(const Lista *lista);

/**
 * @brief Retorna a quantidade de lanches na lista.
 *
 * @param lista Lista a ser consultada.
 *
 * @return Quantidade de elementos, ou 0 se a lista for NULL.
 */
size_t lista_tamanho(const Lista *lista);

/**
 * @brief Insere um lanche no início da lista.
 *
 * @param lista Lista de destino.
 * @param lanche Lanche a ser inserido.
 *
 * @return true se inseriu; false se a lista for NULL ou o malloc falhar.
 */
bool lista_inserir_inicio(Lista *lista, Lanche lanche);

/**
 * @brief Insere um lanche no fim da lista.
 *
 * @param lista Lista de destino.
 * @param lanche Lanche a ser inserido.
 *
 * @return true se inseriu; false se a lista for NULL ou o malloc falhar.
 */
bool lista_inserir_fim(Lista *lista, Lanche lanche);

/**
 * @brief Remove o primeiro lanche.
 *
 * @param lista Lista de origem.
 * @param lanche Recebe o lanche removido (pode ser NULL).
 *
 * @return true se removeu; false se a lista estiver vazia.
 */
bool lista_remover_inicio(Lista *lista, Lanche *lanche);

/**
 * @brief Remove o último lanche.
 *
 * @param lista Lista de origem.
 * @param lanche Recebe o lanche removido (pode ser NULL).
 *
 * @return true se removeu; false se a lista estiver vazia.
 */
bool lista_remover_fim(Lista *lista, Lanche *lanche);

/**
 * @brief Iterador apontando para o primeiro elemento.
 *
 * @param lista Lista a ser percorrida.
 *
 * @return Iterador (inválido se a lista estiver vazia).
 */
ListaIterador lista_primeiro(const Lista *lista);

/**
 * @brief Iterador apontando para o último elemento.
 *
 * @param lista Lista a ser percorrida.
 *
 * @return Iterador (inválido se a lista estiver vazia).
 */
ListaIterador lista_ultimo(const Lista *lista);

/**
 * @brief Verifica se o iterador aponta para algum elemento.
 *
 * @param it Iterador.
 *
 * @return false se estiver no sentinela.
 */
bool lista_iter_valido(ListaIterador it);

/**
 * @brief Anda para o próximo elemento.
 *
 * @param it Iterador.
 */
void lista_iter_avancar(ListaIterador *it);

/**
 * @brief Volta para o elemento anterior.
 *
 * @param it Iterador.
 */
void lista_iter_retroceder(ListaIterador *it);

/**
 * @brief Copia o lanche apontado pelo iterador.
 *
 * @param it Iterador.
 * @param lanche Recebe a cópia.
 *
 * @return false se o iterador for inválido.
 */
bool lista_iter_obter(ListaIterador it, Lanche *lanche);

/**
 * @brief Troca o lanche apontado pelo iterador (usado para editar).
 *
 * @param it Iterador.
 * @param lanche Novo valor.
 *
 * @return false se o iterador for inválido.
 */
bool lista_iter_alterar(ListaIterador it, Lanche lanche);

/**
 * @brief Insere um lanche antes da posição do iterador.
 *
 * Se o iterador estiver no sentinela, insere no fim.
 *
 * @param lista Lista do iterador.
 * @param it Posição de referência.
 * @param lanche Lanche a ser inserido.
 *
 * @return false se o iterador não for dessa lista ou o malloc falhar.
 */
bool lista_inserir_antes(Lista *lista, ListaIterador it, Lanche lanche);

/**
 * @brief Remove o lanche apontado pelo iterador.
 *
 * Depois de remover, o iterador vai para o próximo elemento.
 *
 * @param lista Lista do iterador.
 * @param it Iterador do elemento a remover.
 * @param lanche Recebe o lanche removido (pode ser NULL).
 *
 * @return false se o iterador for inválido ou de outra lista.
 */
bool lista_remover_em(Lista *lista, ListaIterador *it, Lanche *lanche);

#endif
