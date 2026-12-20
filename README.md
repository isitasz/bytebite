
# ByteBite

um sistema de gerenciamento de pedidos de lanchonete desenvolvido em C.

o ByteBite é uma pequena aplicação desenvolvida para auxiliar no gerenciamento de uma lanchonete, permitindo organizar os itens do cardápio e controlar os pedidos realizados pelos clientes.

## Funcionalidades

- gerenciamento dos itens do cardápio.
- cadastro e consulta de pedidos.
- organização dos pedidos em ordem de chegada.
- processamento dos pedidos pela cozinha.


## Requisitos

- compilador GCC.
- make.
- Doxygen (só para gerar a documentação).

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

após a compilação, execute:

```bash
./build/bytebite
```

## Como usar:

ao iniciar, o cardápio já vem com alguns itens e aparece o menu:

```text
1 - Ver cardápio
2 - Adicionar item
3 - Remover item
4 - Registrar pedido
5 - Ver fila de pedidos
6 - Processar próximo pedido
0 - Sair
```

- **adicionar item:** pede o nome e o preço (pode usar ponto ou vírgula).
- **remover item:** pede o id do item.
- **registrar pedido:** pede o número da mesa e o id do item.
- **processar próximo pedido:** tira da fila o pedido mais antigo.

---

# Detalhes Técnicos

## Estruturas de dados

o projeto implementou as seguintes estruturas:

- **lista duplamente encadeada circular com sentinela:** utilizada para gerenciar os itens do cardápio. a remoção de um item no meio da lista é feita com um iterador.
- **fila circular dinâmica:** utilizada para organizar os pedidos em ordem FIFO.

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

para compilar e executar os testes automatizados:

```bash
make test
```

## Documentação

a documentação técnica do projeto foi gerada utilizando Doxygen.

para gerar a documentação:

```bash
make docs
```

os arquivos gerados ficam disponíveis no diretório `docs/`.

[disponibilização online](https://isitasz.github.io/bytebite)

## Histórico de desenvolvimento

o desenvolvimento do projeto pode ser acompanhado pelo histórico de commits do repositório, que registra as alterações e implementações realizadas ao longo do trabalho.

## Colaboradores

- [Isabella Camillo](https://github.com/isitasz) - implementação da fila e dos testes da fila, interface da lista (`lista.h`), Makefile e Doxyfile, organização do repositório, documentação do projeto, e na main o menu e a parte dos pedidos (fila).
- [Victória Furlan](https://github.com/VickyBeets/) - implementação da lista (`lista.c`) e dos testes da lista, e na main a parte do cardápio (lista).
