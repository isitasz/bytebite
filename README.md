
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

## Compilação

clone o repositório:

```bash
git clone https://github.com/SEU-USUARIO/bytebite.git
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

WIP

---

# Detalhes Técnicos

## Estruturas de dados

o projeto implementou as seguintes estruturas:

- **lista duplamente encadeada circular com sentinela:** utilizada para gerenciar os itens do cardápio.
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
├── docs/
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

## Histórico de desenvolvimento

o desenvolvimento do projeto pode ser acompanhado pelo histórico de commits do repositório, que registra as alterações e implementações realizadas ao longo do trabalho.

## Colaboradores

- [Isabella Camillo](https://github.com/isitasz) - implementação da fila, organização do repositório, documentação do projeto, desenvolvimento da main.
- [Victoria Camargo](https://github.com/VIckt01) - implementação da pilha, desenvolvimento da main.
- [Victória Furlan](https://github.com/VickyBeets/) - implementação da lista, desenvolvimento da main.
