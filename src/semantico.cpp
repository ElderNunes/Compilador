#include "semantico.h"
#include <cstdio>

void semanticoInicializar(Semantico *semantico) {
    semantico->simbolos.clear();
    semantico->erro = false;
}

const Simbolo *semanticoBuscar(
    const Semantico *semantico,
    const std::string &nome
) {
    auto encontrado = semantico->simbolos.find(nome);

    if (encontrado == semantico->simbolos.end()) {
        return nullptr;
    }

    return &encontrado->second;
}

bool semanticoErro(
    Semantico *semantico,
    int linha,
    const std::string &descricao
) {
    if (!semantico->erro) {
        fprintf(
            stderr,
            "Erro semântico na linha %d: %s\n",
            linha,
            descricao.c_str()
        );
    }

    semantico->erro = true;
    return false;
}

bool semanticoDeclarar(
    Semantico *semantico,
    const std::string &nome,
    TipoSemantico tipo,
    int linha
) {
    if (semantico->erro) {
        return false;
    }

    const Simbolo *existente = semanticoBuscar(semantico, nome);

    if (existente != nullptr) {
        return semanticoErro(
            semantico,
            linha,
            "variável '" + nome +
            "' já declarada na linha " +
            std::to_string(existente->linhaDeclaracao)
        );
    }

    Simbolo simbolo{nome, tipo, linha};
    semantico->simbolos.emplace(nome, simbolo);

    return true;
}

const Simbolo *semanticoExigirDeclarada(
    Semantico *semantico,
    const std::string &nome,
    int linha
) {
    if (semantico->erro) {
        return nullptr;
    }

    const Simbolo *simbolo = semanticoBuscar(semantico, nome);

    if (simbolo == nullptr) {
        semanticoErro(
            semantico,
            linha,
            "variável '" + nome + "' não declarada"
        );

        return nullptr;
    }

    return simbolo;
}