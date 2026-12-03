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

# Executa a suíte léxica e sintática da gramática repaginada.
test: $(TARGET)
	bash tests/executar_testes.sh ./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Recompila os objetos necessários quando um header é alterado.
-include $(DEPENDENCIES)
