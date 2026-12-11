# ByteBite

sistema de gerenciamento de pedidos de lanchonete desenvolvido em C.

o ByteBite é uma pequena aplicação pra ajudar no gerenciamento de uma lanchonete, organizando os itens do cardápio e os pedidos feitos pelos clientes.

## Funcionalidades

- gerenciamento dos itens do cardápio.
- cadastro de pedidos pelos clientes.
- organização dos pedidos em ordem de chegada.
- processamento dos pedidos pela cozinha.

## Requisitos

- compilador GCC.
- make.
- doxygen (opcional, pra gerar a documentação).

## Compilação

clone o repositório:

```bash
git clone https://github.com/isitasz/bytebite.git
cd bytebite
```

compile o projeto:

```bash
make
```

## Execução

```bash
./build/bytebite
```

## Como usar

o programa já começa com 5 lanches no cardápio pra facilitar os testes. no menu principal dá pra escolher entre:

- **gerente:** ver o cardápio (normal ou de trás pra frente), adicionar, editar e excluir lanches. não deixa repetir ID e não deixa excluir lanche que ainda tem pedido na fila.
- **cliente:** digita o número da mesa e vai escolhendo os lanches pelo ID. se o ID não existir no cardápio o pedido não é aceito. digita 0 pra terminar.
- **cozinha:** mostra o próximo pedido, lista todos os que estão esperando e tira da fila quando o pedido fica pronto (ordem de chegada).

---

# Detalhes Técnicos

## Estruturas de dados

### Lista duplamente encadeada circular com sentinela (`lista.h` / `lista.c`)

guarda o cardápio (`Lanche`: id, nome e preço), em ordem crescente de ID.

- o sentinela não guarda lanche: `sentinela.prox` é o primeiro e `sentinela.ant` é o último. com a lista vazia os dois apontam pro próprio sentinela, então não precisa tratar `NULL` na inserção/remoção.
- o sentinela fica dentro da `struct lista`, os outros nós são alocados com `malloc`.
- nas pontas: `lista_inserir_inicio`, `lista_inserir_fim`, `lista_remover_inicio`, `lista_remover_fim`.
- no meio a gente usa iterador: `lista_primeiro`, `lista_ultimo`, `lista_iter_avancar`, `lista_iter_retroceder`, `lista_iter_obter`, `lista_iter_alterar`, `lista_inserir_antes` e `lista_remover_em`.
- o `main.c` não enxerga os campos do nó, só usa as funções.
- inserções/remoções nas pontas e via iterador são O(1); busca por ID, inserção ordenada e destruir são O(n).

### Fila circular dinâmica (`fila.h` / `fila.c`)

guarda os pedidos (`Pedido`: mesa e ID do lanche) por ordem de chegada.

- vetor alocado dinamicamente e usado de forma circular (`inicio` + `tamanho`, índice módulo `capacidade`).
- quando enche, a capacidade dobra com `realloc`. se os elementos estiverem dando a volta no vetor, a parte do começo é movida pra depois da parte antiga pra manter a ordem.
- `fila_obter` só consulta (usado pra listar os pedidos), a remoção é sempre pela frente.
- enfileirar é O(1) amortizado (O(n) quando cresce); desenfileirar, próximo e obter são O(1).

## Árvore do projeto

```text
.
├── include/
│   ├── fila.h
│   └── lista.h
├── src/
│   ├── fila.c
│   ├── lista.c
│   └── main.c
├── tests/
│   ├── test_fila.c
│   └── test_lista.c
├── Makefile
├── Doxyfile
└── README.md
```

## Testes unitários

```bash
make test         # todos os testes
make test-fila    # apenas a fila
make test-lista   # apenas a lista
```

os testes cobrem as operações das estruturas e os casos de erro (estrutura vazia, ponteiro NULL, iterador inválido, crescimento da fila).

pra conferir vazamento de memória:

```bash
valgrind --leak-check=full ./build/test_lista
valgrind --leak-check=full ./build/test_fila
```

## Documentação

```bash
make docs
```

a documentação fica em `docs/html/index.html`.

## Histórico de desenvolvimento

o desenvolvimento do projeto pode ser acompanhado pelo histórico de commits do repositório.

## Colaboradores

- [Isabella Camillo](https://github.com/isitasz) - implementação da fila, organização do repositório, documentação do projeto.
- [Victoria Camargo](https://github.com/VIckt01) - implementação da lista duplamente encadeada circular com sentinela e iteradores, testes unitários da lista, modo gerente (cadastro, edição e exclusão do cardápio).
- [Victória Furlan](https://github.com/VickyBeets/) - menu principal, modos cliente e cozinha, validação das entradas do usuário, integração da lista com a fila, seção "como usar" e detalhes técnicos do README.