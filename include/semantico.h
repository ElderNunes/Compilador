#ifndef SEMANTICO_H
#define SEMANTICO_H

#include <string>
#include <unordered_map>

// Tipos usados nas verificações semânticas.
enum class TipoSemantico {
    INTEIRO,
    REAL,
    LOGICO,
    INVALIDO
};

// Informações de uma variável declarada.
struct Simbolo {
    std::string nome;
    TipoSemantico tipo;
    int linhaDeclaracao;
};

// Estado semântico de uma análise.
struct Semantico {
    std::unordered_map<std::string, Simbolo> simbolos;
    bool erro;
};

// Inicia uma análise com tabela vazia e sem erros.
void semanticoInicializar(Semantico *semantico);

// Consulta um nome. Retorna nullptr quando ele não existe.
const Simbolo *semanticoBuscar(
    const Semantico *semantico,
    const std::string &nome
);

// Apresenta o primeiro erro semântico e registra a falha.
bool semanticoErro(
    Semantico *semantico,
    int linha,
    const std::string &descricao
);

// Registra uma variável e rejeita declarações duplicadas.
bool semanticoDeclarar(
    Semantico *semantico,
    const std::string &nome,
    TipoSemantico tipo,
    int linha
);

// Retorna o símbolo ou registra erro quando o nome não foi declarado.
const Simbolo *semanticoExigirDeclarada(
    Semantico *semantico,
    const std::string &nome,
    int linha
);

#endif