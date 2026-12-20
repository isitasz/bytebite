/**
 * @file main.c
 * @brief Programa principal do ByteBite.
 *
 * Menu em texto. O cardápio fica guardado em uma lista e os pedidos
 * em uma fila.
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "fila.h"
#include "lista.h"

#define TAM_LINHA 100
#define CAPACIDADE_INICIAL 4

/* funções do cardápio, parte da Victória Furlan.
   as definições ficam na seção "cardápio" mais abaixo */

/* procura um item pelo id. se achar, copia o item em *encontrado */
static bool buscar_item(Lista *cardapio, int id, Item *encontrado);

/* coloca uns itens no cardápio quando o programa começa.
   cada item usa *proximo_id como id e depois soma 1. false se faltar memória */
static bool carregar_cardapio(Lista *cardapio, int *proximo_id);

/* mostra todos os itens do cardápio */
static void listar_cardapio(Lista *cardapio);

/* pede nome e preço e coloca o item no fim do cardápio, com id *proximo_id */
static void adicionar_item(Lista *cardapio, int *proximo_id);

/* pede o id de um item e remove ele do cardápio, usando o iterador */
static void remover_item(Lista *cardapio);



/* leitura do teclado (usada pelas duas partes) */

/* lê uma linha e tira o \n do final. devolve false se a entrada acabou.
   se a linha for maior que o buffer, joga o resto fora */
static bool ler_linha(const char *msg, char *buffer, size_t tamanho) {
    printf("%s", msg);

    if (fgets(buffer, (int)tamanho, stdin) == NULL) {
        return false;
    }

    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    return true;
}

/* devolve o número digitado, ou -1 se não for um número */
static int ler_inteiro(const char *msg) {
    char linha[TAM_LINHA];
    int valor;
    char extra;

    if (!ler_linha(msg, linha, sizeof(linha))) {
        return -1;
    }

    /* o %c pega qualquer coisa que sobrar depois do número (ex.: "3abc") */
    if (sscanf(linha, "%d %c", &valor, &extra) != 1) {
        return -1;
    }

    return valor;
}

/* devolve o preço digitado (aceita ponto ou vírgula), ou -1 se for inválido */
static double ler_preco(const char *msg) {
    char linha[TAM_LINHA];
    double valor;
    char extra;

    if (!ler_linha(msg, linha, sizeof(linha))) {
        return -1;
    }

    for (char *c = linha; *c != '\0'; c++) {
        if (*c == ',') {
            *c = '.';
        }
    }

    if (sscanf(linha, "%lf %c", &valor, &extra) != 1 || valor <= 0) {
        return -1;
    }

    return valor;
}


/* cardápio (lista) - parte da Victória Furlan */

static bool buscar_item(Lista *cardapio, int id, Item *encontrado) {
    ListaIter *iter = lista_iter_criar(cardapio);
    Item item;
    bool achou = false;

    if (iter == NULL) {
        return false;
    }

    while (lista_iter_obter(iter, &item)) {
        if (item.id == id) {
            *encontrado = item;
            achou = true;
            break;
        }
        lista_iter_avancar(iter);
    }

    lista_iter_destruir(iter);
    return achou;
}

/* monta um item com o próximo id livre e coloca no fim do cardápio */
static bool inserir_item(Lista *cardapio, int *proximo_id, const char *nome, double preco) {
    Item item;

    item.id = *proximo_id;
    strncpy(item.nome, nome, NOME_ITEM_MAX - 1);
    item.nome[NOME_ITEM_MAX - 1] = '\0';
    item.preco = preco;

    if (!lista_inserir_fim(cardapio, item)) {
        return false;
    }

    (*proximo_id)++;
    return true;
}

static bool carregar_cardapio(Lista *cardapio, int *proximo_id) {
    return inserir_item(cardapio, proximo_id, "X-Burguer", 18.90) &&
           inserir_item(cardapio, proximo_id, "X-Salada", 21.50) &&
           inserir_item(cardapio, proximo_id, "Misto quente", 12.00) &&
           inserir_item(cardapio, proximo_id, "Batata frita", 14.00) &&
           inserir_item(cardapio, proximo_id, "Suco natural", 9.00);
}

static void listar_cardapio(Lista *cardapio) {
    if (lista_vazia(cardapio)) {
        printf("\nO cardápio está vazio.\n");
        return;
    }

    ListaIter *iter = lista_iter_criar(cardapio);
    Item item;

    if (iter == NULL) {
        printf("\nErro de memória ao mostrar o cardápio.\n");
        return;
    }

    printf("\n--- Cardápio ---\n");

    while (lista_iter_obter(iter, &item)) {
        printf("%3d - %-30s R$ %.2f\n", item.id, item.nome, item.preco);
        lista_iter_avancar(iter);
    }

    lista_iter_destruir(iter);
}

static void adicionar_item(Lista *cardapio, int *proximo_id) {
    char nome[TAM_LINHA];

    if (!ler_linha("Nome: ", nome, sizeof(nome))) {
        return;
    }

    if (strlen(nome) == 0) {
        printf("O nome não pode ficar vazio.\n");
        return;
    }

    if (strlen(nome) >= NOME_ITEM_MAX) {
        printf("Nome muito grande (máximo %d letras).\n", NOME_ITEM_MAX - 1);
        return;
    }

    double preco = ler_preco("Preço: ");

    if (preco <= 0) {
        printf("Preço inválido.\n");
        return;
    }

    int id = *proximo_id;

    if (!inserir_item(cardapio, proximo_id, nome, preco)) {
        printf("Erro de memória, o item não foi adicionado.\n");
        return;
    }

    printf("Item adicionado com id %d.\n", id);
}

static void remover_item(Lista *cardapio) {
    int id = ler_inteiro("ID do item: ");
    ListaIter *iter = lista_iter_criar(cardapio);
    Item item;

    if (iter == NULL) {
        printf("Erro de memória.\n");
        return;
    }

    /* anda até achar o id; se chegar no fim, não existe */
    while (lista_iter_obter(iter, &item) && item.id != id) {
        lista_iter_avancar(iter);
    }

    if (lista_iter_remover(iter, &item)) {
        printf("%s removido do cardápio.\n", item.nome);
    } else {
        printf("Não existe item com id %d.\n", id);
    }

    lista_iter_destruir(iter);
}


/* pedidos (fila) - parte da Isabella Camillo */

static void registrar_pedido(Lista *cardapio, Fila *pedidos) {
    int mesa = ler_inteiro("Mesa: ");

    if (mesa <= 0) {
        printf("Mesa inválida.\n");
        return;
    }

    int id = ler_inteiro("ID do item: ");
    Item item;

    if (!buscar_item(cardapio, id, &item)) {
        printf("Não existe item com id %d.\n", id);
        return;
    }

    Pedido pedido = {mesa, id};

    if (!fila_enfileirar(pedidos, pedido)) {
        printf("Erro de memória, o pedido não foi registrado.\n");
        return;
    }

    printf("Pedido registrado: mesa %d, %s.\n", mesa, item.nome);
}

/* mostra os pedidos do mais antigo pro mais novo, sem tirar da fila */
static void mostrar_fila(const Fila *pedidos, Lista *cardapio) {
    if (fila_vazia(pedidos)) {
        printf("\nNão há pedidos na fila.\n");
        return;
    }

    printf("\n--- Fila de pedidos ---\n");

    for (size_t i = 0; i < fila_tamanho(pedidos); i++) {
        Pedido pedido;
        Item item;

        fila_obter(pedidos, i, &pedido);

        if (buscar_item(cardapio, pedido.id_lanche, &item)) {
            printf("%zu. Mesa %d: %s\n", i + 1, pedido.mesa, item.nome);
        } else {
            printf("%zu. Mesa %d: (item removido do cardápio)\n",
                   i + 1, pedido.mesa);
        }
    }
}

/* tira o pedido mais antigo da fila, como se a cozinha tivesse terminado */
static void processar_pedido(Lista *cardapio, Fila *pedidos) {
    Pedido pedido;
    Item item;

    if (!fila_desenfileirar(pedidos, &pedido)) {
        printf("\nNão há pedidos na fila.\n");
        return;
    }

    if (buscar_item(cardapio, pedido.id_lanche, &item)) {
        printf("\nPedido pronto: mesa %d, %s.\n", pedido.mesa, item.nome);
    } else {
        printf("\nPedido pronto: mesa %d (item removido do cardápio).\n",
               pedido.mesa);
    }
}


static void mostrar_menu(size_t pedidos_na_fila) {
    printf("\n=== ByteBite (pedidos na fila: %zu) ===\n", pedidos_na_fila);
    printf("1 - Ver cardápio\n");
    printf("2 - Adicionar item\n");
    printf("3 - Remover item\n");
    printf("4 - Registrar pedido\n");
    printf("5 - Ver fila de pedidos\n");
    printf("6 - Processar próximo pedido\n");
    printf("0 - Sair\n");
}

int main(void) {
    Lista *cardapio = lista_criar();
    Fila *pedidos = fila_criar(CAPACIDADE_INICIAL);
    int proximo_id = 1;
    int opcao;

    if (cardapio == NULL || pedidos == NULL ||
        !carregar_cardapio(cardapio, &proximo_id)) {
        printf("Erro de memória ao iniciar o programa.\n");
        lista_destruir(cardapio);
        fila_destruir(pedidos);
        return 1;
    }

    do {
        mostrar_menu(fila_tamanho(pedidos));
        opcao = ler_inteiro("Opção: ");

        if (feof(stdin)) {
            break;
        }

        switch (opcao) {
            case 1:
                listar_cardapio(cardapio);
                break;
            case 2:
                adicionar_item(cardapio, &proximo_id);
                break;
            case 3:
                remover_item(cardapio);
                break;
            case 4:
                registrar_pedido(cardapio, pedidos);
                break;
            case 5:
                mostrar_fila(pedidos, cardapio);
                break;
            case 6:
                processar_pedido(cardapio, pedidos);
                break;
            case 0:
                printf("\nEncerrando.\n");
                break;
            default:
                printf("\nOpção inválida.\n");
                break;
        }
    } while (opcao != 0);

    lista_destruir(cardapio);
    fila_destruir(pedidos);

    return 0;
}
