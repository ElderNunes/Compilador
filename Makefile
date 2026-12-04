# Compilador e opções comuns a todos os arquivos C++.
CXX := g++
CPPFLAGS := -Iinclude
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic

# Arquivos-fonte, objetos e dependências geradas automaticamente.
TARGET := lexer
BUILD_DIR := build
SOURCES := src/main.cpp src/lexer.cpp src/token.cpp src/parser.cpp src/parser_comandos.cpp src/semantico.cpp
OBJECTS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
DEPENDENCIES := $(OBJECTS:.o=.d)

# Entrada padrão do alvo run.
ARQUIVO ?= tests/sintatico/validos/minimo.gyh

# Testes unitários da tabela de símbolos e das regras de tipos.
UNIT_TESTS := $(BUILD_DIR)/teste_semantico $(BUILD_DIR)/teste_semantico_tipos

.PHONY: all run test clean

all: $(TARGET)

# Liga os objetos e cria o executável final.
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

# Compila cada fonte separadamente dentro de build/.
$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET) "$(ARQUIVO)"

$(BUILD_DIR)/teste_%: tests/teste_%.cpp src/semantico.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

# Executa os testes unitários e a suíte léxica, sintática e semântica.
test: $(TARGET) $(UNIT_TESTS)
	@for teste in $(UNIT_TESTS); do \
		./$$teste >/dev/null 2>&1 \
			&& printf '[OK] %s\n' "$$teste" \
			|| { printf '[FALHOU] %s\n' "$$teste"; exit 1; }; \
	done
	bash tests/executar_testes.sh ./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Recompila os objetos necessários quando um header é alterado.
-include $(DEPENDENCIES)
