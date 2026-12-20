
CC = gcc

CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -Iinclude
LDFLAGS =

SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build

APP = $(BUILD_DIR)/bytebite
TEST_QUEUE = $(BUILD_DIR)/test_fila
TEST_LIST = $(BUILD_DIR)/test_lista

APP_SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/fila.c $(SRC_DIR)/lista.c
QUEUE_TEST_SOURCES = $(TEST_DIR)/test_fila.c $(SRC_DIR)/fila.c
LIST_TEST_SOURCES = $(TEST_DIR)/test_lista.c $(SRC_DIR)/lista.c

.PHONY: all clean test test-fila test-lista docs help

all: $(APP)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(APP): $(APP_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $(APP) $(LDFLAGS)

$(TEST_QUEUE): $(QUEUE_TEST_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(QUEUE_TEST_SOURCES) -o $(TEST_QUEUE) $(LDFLAGS)

$(TEST_LIST): $(LIST_TEST_SOURCES) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LIST_TEST_SOURCES) -o $(TEST_LIST) $(LDFLAGS)

test-fila: $(TEST_QUEUE)
	./$(TEST_QUEUE)

test-lista: $(TEST_LIST)
	./$(TEST_LIST)

test: test-fila test-lista

docs:
	doxygen Doxyfile

clean:
	rm -rf $(BUILD_DIR) docs/html docs/latex

help:
	@echo "ByteBite - Comandos disponíveis:"
	@echo "  make          - Compilar aplicação"
	@echo "  make test     - Executar todos os testes"
	@echo "  make test-fila - Executar testes da fila"
	@echo "  make test-lista - Executar testes da lista"
	@echo "  make docs     - Gerar documentação Doxygen"
	@echo "  make clean    - Remover arquivos gerados"
	@echo "  make help     - Mostrar esta ajuda"

