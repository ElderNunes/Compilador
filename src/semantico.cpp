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

const char *semanticoNomeTipo(TipoSemantico tipo) {
    switch (tipo) {
        case TipoSemantico::INTEIRO: return "inteiro";
        case TipoSemantico::REAL:    return "real";
        case TipoSemantico::LOGICO:  return "lógico";
        default:                     return "inválido";
    }
}

static bool ehNumerico(TipoSemantico tipo) {
    return tipo == TipoSemantico::INTEIRO || tipo == TipoSemantico::REAL;
}

// Registra o erro de uma operação cujos operandos não são aceitos.
static TipoSemantico operacaoIncompativel(
    Semantico *semantico,
    const char *operador,
    TipoSemantico esquerda,
    TipoSemantico direita,
    int linha
) {
    semanticoErro(
        semantico,
        linha,
        std::string("operador '") + operador +
        "' não aceita operandos dos tipos " +
        semanticoNomeTipo(esquerda) + " e " + semanticoNomeTipo(direita)
    );

    return TipoSemantico::INVALIDO;
}

TipoSemantico semanticoTipoAritmetico(
    Semantico *semantico,
    const char *operador,
    TipoSemantico esquerda,
    TipoSemantico direita,
    int linha
) {
    if (!ehNumerico(esquerda) || !ehNumerico(direita)) {
        return operacaoIncompativel(
            semantico, operador, esquerda, direita, linha
        );
    }

    if (operador[0] == '/') {
        return TipoSemantico::REAL;
    }

    if (esquerda == TipoSemantico::REAL || direita == TipoSemantico::REAL) {
        return TipoSemantico::REAL;
    }

    return TipoSemantico::INTEIRO;
}

TipoSemantico semanticoTipoComparacao(
    Semantico *semantico,
    const char *operador,
    TipoSemantico esquerda,
    TipoSemantico direita,
    int linha
) {
    if (!ehNumerico(esquerda) || !ehNumerico(direita)) {
        return operacaoIncompativel(
            semantico, operador, esquerda, direita, linha
        );
    }

    return TipoSemantico::LOGICO;
}

TipoSemantico semanticoTipoBooleano(
    Semantico *semantico,
    const char *operador,
    TipoSemantico esquerda,
    TipoSemantico direita,
    int linha
) {
    if (esquerda != TipoSemantico::LOGICO ||
        direita != TipoSemantico::LOGICO) {
        return operacaoIncompativel(
            semantico, operador, esquerda, direita, linha
        );
    }

    return TipoSemantico::LOGICO;
}

bool semanticoVerificarAtribuicao(
    Semantico *semantico,
    const std::string &destino,
    TipoSemantico tipoDestino,
    TipoSemantico tipoExpressao,
    int linha
) {
    bool compativel =
        (tipoDestino == TipoSemantico::INTEIRO &&
         tipoExpressao == TipoSemantico::INTEIRO) ||
        (tipoDestino == TipoSemantico::REAL && ehNumerico(tipoExpressao));

    if (compativel) {
        return true;
    }

    return semanticoErro(
        semantico,
        linha,
        "não é possível atribuir expressão do tipo " +
        std::string(semanticoNomeTipo(tipoExpressao)) +
        " à variável '" + destino + "' do tipo " +
        semanticoNomeTipo(tipoDestino)
    );
}
