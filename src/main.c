/**
 * @file main.c
 * @brief ByteBite: cardápio (lista), pedidos (fila) e menus.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fila.h"
#include "lista.h"

// se a linha digitada não coube no buffer, joga o resto fora
void limpar_resto(char *linha) {
    if (strchr(linha, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

// lê um inteiro do teclado; retorna 0 se a entrada acabar (EOF)
int ler_int(const char *msg, int *valor) {
    char linha[100];

    while (1) {
        printf("%s", msg);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return 0;
        }
        limpar_resto(linha);

        char extra;
        if (sscanf(linha, "%d %c", valor, &extra) == 1) {
            return 1;
        }

        printf("Digite um numero valido.\n");
    }
}

// lê uma linha de texto e tira o \n do final
int ler_texto(const char *msg, char *texto, int tam) {
    printf("%s", msg);

    if (fgets(texto, tam, stdin) == NULL) {
        return 0;
    }
    limpar_resto(texto);

    texto[strcspn(texto, "\n")] = '\0';
    return 1;
}

// procura o lanche pelo id, se não achar o iterador volta inválido
ListaIterador buscar_lanche(const Lista *cardapio, int id) {
    ListaIterador it = lista_primeiro(cardapio);
    Lanche l;

    while (lista_iter_obter(it, &l)) {
        if (l.id == id) {
            break;
        }
        lista_iter_avancar(&it);
    }

    return it;
}

// insere mantendo o cardápio ordenado pelo id
int inserir_ordenado(Lista *cardapio, Lanche novo) {
    ListaIterador it = lista_primeiro(cardapio);
    Lanche l;

    while (lista_iter_obter(it, &l) && l.id < novo.id) {
        lista_iter_avancar(&it);
    }

    return lista_inserir_antes(cardapio, it, novo);
}

// converte o texto em preço, aceita 12,50 ou 12.50; retorna 0 se for inválido
int converter_preco(char *texto, double *preco) {
    char *virgula = strchr(texto, ',');
    if (virgula != NULL) {
        *virgula = '.';
    }

    char extra;
    if (sscanf(texto, "%lf %c", preco, &extra) != 1 || *preco <= 0) {
        return 0;
    }

    return 1;
}

Lanche novo_lanche(int id, const char *nome, double preco) {
    Lanche l;
    l.id = id;
    strncpy(l.nome, nome, TAM_NOME - 1);
    l.nome[TAM_NOME - 1] = '\0';
    l.preco = preco;
    return l;
}

void mostrar_cardapio(const Lista *cardapio, int crescente) {
    if (lista_vazia(cardapio)) {
        printf("\nCardapio vazio.\n");
        return;
    }

    printf("\n ID  | Lanche                    | Preco\n");
    printf("-----+---------------------------+---------\n");

    ListaIterador it;
    if (crescente) {
        it = lista_primeiro(cardapio);
    } else {
        it = lista_ultimo(cardapio);
    }

    Lanche l;
    while (lista_iter_obter(it, &l)) {
        printf(" %-3d | %-25s | R$ %.2f\n", l.id, l.nome, l.preco);

        if (crescente) {
            lista_iter_avancar(&it);
        } else {
            lista_iter_retroceder(&it);
        }
    }
}

// verifica se tem algum pedido na fila com esse lanche
int tem_pedido(const Fila *pedidos, int id) {
    Pedido p;

    for (size_t i = 0; fila_obter(pedidos, i, &p); i++) {
        if (p.id_lanche == id) {
            return 1;
        }
    }

    return 0;
}

void mostrar_pedido(const Lista *cardapio, Pedido p) {
    Lanche l;

    if (lista_iter_obter(buscar_lanche(cardapio, p.id_lanche), &l)) {
        printf("Mesa %d - %s\n", p.mesa, l.nome);
    } else {
        printf("Mesa %d - lanche %d\n", p.mesa, p.id_lanche);
    }
}

/* ---------- gerente ---------- */

void adicionar_lanche(Lista *cardapio) {
    int id;
    char nome[100];
    char preco_txt[50];
    double preco;

    if (!ler_int("ID: ", &id)) return;

    if (id <= 0) {
        printf("ID tem que ser positivo.\n");
        return;
    }

    if (lista_iter_valido(buscar_lanche(cardapio, id))) {
        printf("Ja existe lanche com esse ID.\n");
        return;
    }

    if (!ler_texto("Nome: ", nome, sizeof(nome))) return;

    if (strlen(nome) == 0 || strlen(nome) >= TAM_NOME) {
        printf("Nome invalido.\n");
        return;
    }

    if (!ler_texto("Preco: ", preco_txt, sizeof(preco_txt))) return;

    if (!converter_preco(preco_txt, &preco)) {
        printf("Preco invalido.\n");
        return;
    }

    if (inserir_ordenado(cardapio, novo_lanche(id, nome, preco))) {
        printf("Lanche adicionado!\n");
    } else {
        printf("Erro de memoria ao adicionar.\n");
    }
}

void editar_lanche(Lista *cardapio) {
    int id;
    char texto[100];
    Lanche l;

    if (!ler_int("ID do lanche: ", &id)) return;

    ListaIterador it = buscar_lanche(cardapio, id);

    if (!lista_iter_obter(it, &l)) {
        printf("Lanche nao encontrado.\n");
        return;
    }

    printf("Atual: %s - R$ %.2f\n", l.nome, l.preco);
    printf("(enter para manter)\n");

    if (!ler_texto("Novo nome: ", texto, sizeof(texto))) return;

    if (strlen(texto) >= TAM_NOME) {
        printf("Nome muito grande.\n");
        return;
    }
    if (strlen(texto) > 0) {
        strcpy(l.nome, texto);
    }

    if (!ler_texto("Novo preco: ", texto, sizeof(texto))) return;

    if (strlen(texto) > 0 && !converter_preco(texto, &l.preco)) {
        printf("Preco invalido, nada foi alterado.\n");
        return;
    }

    lista_iter_alterar(it, l);
    printf("Lanche editado!\n");
}

void excluir_lanche(Lista *cardapio, const Fila *pedidos) {
    int id;
    Lanche removido;

    if (!ler_int("ID do lanche: ", &id)) return;

    ListaIterador it = buscar_lanche(cardapio, id);

    if (!lista_iter_valido(it)) {
        printf("Lanche nao encontrado.\n");
        return;
    }

    // não deixa apagar lanche que ainda tem pedido esperando
    if (tem_pedido(pedidos, id)) {
        printf("Esse lanche tem pedidos na fila, nao da pra excluir agora.\n");
        return;
    }

    lista_remover_em(cardapio, &it, &removido);
    printf("%s removido.\n", removido.nome);
}

// retorna 0 se a entrada acabou
int menu_gerente(Lista *cardapio, const Fila *pedidos) {
    int op;

    do {
        printf("\n--- GERENTE ---\n");
        printf("1 - Ver cardapio\n");
        printf("2 - Ver cardapio (ordem inversa)\n");
        printf("3 - Adicionar lanche\n");
        printf("4 - Editar lanche\n");
        printf("5 - Excluir lanche\n");
        printf("0 - Voltar\n");

        if (!ler_int("> ", &op)) return 0;

        switch (op) {
            case 1: mostrar_cardapio(cardapio, 1); break;
            case 2: mostrar_cardapio(cardapio, 0); break;
            case 3: adicionar_lanche(cardapio); break;
            case 4: editar_lanche(cardapio); break;
            case 5: excluir_lanche(cardapio, pedidos); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);

    return 1;
}

/* ---------- cliente ---------- */

int menu_cliente(const Lista *cardapio, Fila *pedidos) {
    int mesa, id;
    Lanche l;

    if (lista_vazia(cardapio)) {
        printf("\nO cardapio esta vazio, volte mais tarde.\n");
        return 1;
    }

    printf("\n--- FAZER PEDIDO ---\n");
    if (!ler_int("Numero da mesa: ", &mesa)) return 0;

    if (mesa <= 0) {
        printf("Mesa invalida.\n");
        return 1;
    }

    while (1) {
        mostrar_cardapio(cardapio, 1);

        if (!ler_int("\nID do lanche (0 para terminar): ", &id)) return 0;

        if (id == 0) {
            printf("Pedido enviado pra cozinha. Obrigado!\n");
            return 1;
        }

        // só aceita se o lanche existir no cardápio
        if (!lista_iter_obter(buscar_lanche(cardapio, id), &l)) {
            printf("Esse lanche nao existe.\n");
            continue;
        }

        Pedido p = { mesa, id };

        if (fila_enfileirar(pedidos, p)) {
            printf("%s adicionado! (%zu pedidos na fila)\n", l.nome, fila_tamanho(pedidos));
        } else {
            printf("Erro de memoria, pedido nao registrado.\n");
        }
    }
}

/* ---------- cozinha ---------- */

void listar_pedidos(const Lista *cardapio, const Fila *pedidos) {
    Pedido p;

    if (fila_vazia(pedidos)) {
        printf("\nNenhum pedido na fila.\n");
        return;
    }

    printf("\nPedidos na fila:\n");
    for (size_t i = 0; fila_obter(pedidos, i, &p); i++) {
        printf("%zu. ", i + 1);
        mostrar_pedido(cardapio, p);
    }
}

int menu_cozinha(const Lista *cardapio, Fila *pedidos) {
    int op;
    Pedido p;

    do {
        printf("\n--- COZINHA (%zu na fila) ---\n", fila_tamanho(pedidos));
        printf("1 - Ver proximo pedido\n");
        printf("2 - Listar pedidos\n");
        printf("3 - Pedido pronto (tirar da fila)\n");
        printf("0 - Voltar\n");

        if (!ler_int("> ", &op)) return 0;

        switch (op) {
            case 1:
                if (fila_proximo(pedidos, &p)) {
                    printf("Proximo: ");
                    mostrar_pedido(cardapio, p);
                } else {
                    printf("Nenhum pedido na fila.\n");
                }
                break;
            case 2:
                listar_pedidos(cardapio, pedidos);
                break;
            case 3:
                if (fila_desenfileirar(pedidos, &p)) {
                    printf("Pronto: ");
                    mostrar_pedido(cardapio, p);
                } else {
                    printf("Nenhum pedido na fila.\n");
                }
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (op != 0);

    return 1;
}

int main(void) {
    Lista *cardapio = lista_criar();
    Fila *pedidos = fila_criar(4);

    if (cardapio == NULL || pedidos == NULL) {
        printf("Erro ao alocar memoria.\n");
        lista_destruir(cardapio);
        fila_destruir(pedidos);
        return 1;
    }

    // alguns lanches pra não começar vazio
    inserir_ordenado(cardapio, novo_lanche(1, "X-Burguer", 18.90));
    inserir_ordenado(cardapio, novo_lanche(2, "X-Salada", 21.50));
    inserir_ordenado(cardapio, novo_lanche(3, "Misto quente", 12.00));
    inserir_ordenado(cardapio, novo_lanche(4, "Batata frita", 14.00));
    inserir_ordenado(cardapio, novo_lanche(5, "Suco natural", 9.00));

    int op;
    int continuar = 1;

    while (continuar) {
        printf("\n===== BYTEBITE =====\n");
        printf("1 - Gerente\n");
        printf("2 - Cliente\n");
        printf("3 - Cozinha\n");
        printf("0 - Sair\n");

        if (!ler_int("> ", &op)) break;

        switch (op) {
            case 1: continuar = menu_gerente(cardapio, pedidos); break;
            case 2: continuar = menu_cliente(cardapio, pedidos); break;
            case 3: continuar = menu_cozinha(cardapio, pedidos); break;
            case 0: continuar = 0; break;
            default: printf("Opcao invalida.\n");
        }
    }

    lista_destruir(cardapio);
    fila_destruir(pedidos);

    printf("Tchau!\n");
    return 0;
}