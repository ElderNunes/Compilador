#include <cstdio>
#include "parser.h"

void parserInicializar(Parser *parser, Lexer *lexer, Semantico *semantico) {
    parser->lexer = lexer;
    parser->semantico = semantico;
    parser->erro = false;

    parserAvancar(parser);
}

bool parserAvancar(Parser *parser) {
    if (parser->erro) {
        return false;
    }

    parser->atual = proximoToken(parser->lexer);

    if (parser->atual.tipo == TOKEN_ERRO) {
        parser->erro = true;
        return false;
    }

    return true;
}

bool parserErro(Parser *parser, const char *esperado) {
    if (!parser->erro) {
        if (parser->atual.tipo == TOKEN_EOF) {
            fprintf(
                stderr,
                "Erro sintático na linha %d: esperado %s antes do fim do arquivo\n",
                parser->atual.linha,
                esperado
            );
        } else {
            fprintf(
                stderr,
                "Erro sintático na linha %d: esperado %s antes de %s (\"%s\")\n",
                parser->atual.linha,
                esperado,
                nomeTipoToken(parser->atual.tipo),
                parser->atual.lexema
            );
        }
    }

    parser->erro = true;
    return false;
}

bool parserConsumir(Parser *parser, TipoToken esperado) {
    if (parser->erro) {
        return false;
    }

    if (parser->atual.tipo != esperado) {
        return parserErro(parser, descricaoTipoToken(esperado));
    }

    if (esperado == TOKEN_EOF) {
        return true;
    }

    return parserAvancar(parser);
}

bool parserTipoVar(Parser *parser) {
    if (parser->erro) {
        return false;
    }

    switch (parser->atual.tipo) {
        case PC_INT:
        case PC_REAL:
            return parserAvancar(parser);

        default:
            return parserErro(parser, "'integer' ou 'float'");
    }
}

bool parserDeclaracao(Parser *parser) {
    // Guarda o nome e a linha antes de consumir a variável.
    Token variavel = parser->atual;

    if (!parserConsumir(parser, VAR)) {
        return false;
    }

    if (!parserConsumir(parser, INI_DELIM)) {
        return false;
    }

    // Guarda o token do tipo antes de avançar.
    TipoToken tokenTipo = parser->atual.tipo;

    if (!parserTipoVar(parser)) {
        return false;
    }

    if (!parserConsumir(parser, FIM_DELIM)) {
        return false;
    }

    // Cadastra somente quando o modo semântico estiver ativado.
    if (parser->semantico != nullptr) {
        TipoSemantico tipo;

        if (tokenTipo == PC_INT) {
            tipo = TipoSemantico::INTEIRO;
        } else {
            tipo = TipoSemantico::REAL;
        }

        bool cadastrou = semanticoDeclarar(
            parser->semantico,
            variavel.lexema,
            tipo,
            variavel.linha
        );

        if (!cadastrou) {
            parser->erro = true;
            return false;
        }
    }

    return true;
}

bool parserListaDeclaracoes(Parser *parser) {
    if (!parserDeclaracao(parser)) {
        return false;
    }

    while (parser->atual.tipo == VAR) {
        if (!parserDeclaracao(parser)) {
            return false;
        }
    }

    return true;
}

bool parserPrograma(Parser *parser) {
    if (!parserConsumir(parser, INI_DELIM)) {
        return false;
    }

    if (!parserConsumir(parser, PC_DEC)) {
        return false;
    }

    if (!parserConsumir(parser, FIM_DELIM)) {
        return false;
    }

    if (!parserListaDeclaracoes(parser)) {
        return false;
    }

    if (!parserConsumir(parser, INI_DELIM)) {
        return false;
    }

    if (!parserConsumir(parser, PC_PROG)) {
        return false;
    }

    if (!parserConsumir(parser, FIM_DELIM)) {
        return false;
    }

    if (!parserListaComandos(parser)) {
        return false;
    }

    return parserConsumir(parser, TOKEN_EOF);
}

bool parserExpressaoAritmetica(Parser *parser, TipoSemantico *tipo) {
    ResultadoExpressao r = parserExpressaoGeral(parser);

    if (r.categoria == CategoriaExpressao::INVALIDA) {
        return false;
    }

    if (r.categoria != CategoriaExpressao::ARITMETICA) {
        return parserErro(parser, "expressão aritmética (sem comparação)");
    }

    if (tipo != nullptr) {
        *tipo = r.tipo;
    }

    return true;
}

bool parserExpressaoRelacional(Parser *parser) {
    ResultadoExpressao r = parserExpressaoGeral(parser);

    if (r.categoria == CategoriaExpressao::INVALIDA) {
        return false;
    }

    if (r.categoria != CategoriaExpressao::RELACIONAL) {
        return parserErro(parser, "condição (comparação)");
    }

    return true;
}

bool parserOperadorRelacional(Parser *parser) {
    if (parser->erro) {
        return false;
    }

    switch (parser->atual.tipo) {
        case OP_REL_MENOR:
        case OP_REL_MENOR_IGUAL:
        case OP_REL_MAIOR:
        case OP_REL_MAIOR_IGUAL:
        case OP_REL_IGUAL:
        case OP_REL_DIF:
            return parserAvancar(parser);

        default:
            return parserErro(
                parser,
                "operador relacional (<, <=, >, >=, == ou <>)"
            );
    }
}

bool parserOperadorBooleano(Parser *parser) {
    if (parser->erro) {
        return false;
    }

    switch (parser->atual.tipo) {
        case OP_BOOL_E:
        case OP_BOOL_OU:
            return parserAvancar(parser);

        default:
            return parserErro(parser, "'and' ou 'or'");
    }
}

// Resultado de falha: o erro já foi registrado.
static ResultadoExpressao resultadoInvalido() {
    return {CategoriaExpressao::INVALIDA, TipoSemantico::INVALIDO};
}

// Os tipos só são calculados quando o modo semântico está ativo.
static bool semanticaAtiva(const Parser *parser) {
    return parser->semantico != nullptr;
}

ResultadoExpressao parserPrimario(Parser *parser) {
    if (parser->erro) {
        return resultadoInvalido();
    }

    switch (parser->atual.tipo) {
        case NUM_INT:
        case NUM_REAL: {
            TipoSemantico tipo = parser->atual.tipo == NUM_INT
                ? TipoSemantico::INTEIRO
                : TipoSemantico::REAL;

            if (!parserAvancar(parser)) {
                return resultadoInvalido();
            }

            return {CategoriaExpressao::ARITMETICA, tipo};
        }

        case VAR: {
            TipoSemantico tipo = TipoSemantico::INVALIDO;

            if (semanticaAtiva(parser)) {
                const Simbolo *simbolo = semanticoExigirDeclarada(
                    parser->semantico,
                    parser->atual.lexema,
                    parser->atual.linha
                );

                if (simbolo == nullptr) {
                    parser->erro = true;
                    return resultadoInvalido();
                }

                tipo = simbolo->tipo;
            }

            if (!parserAvancar(parser)) {
                return resultadoInvalido();
            }

            return {CategoriaExpressao::ARITMETICA, tipo};
        }

        case ABRE_PAR: {
            if (!parserConsumir(parser, ABRE_PAR)) {
                return resultadoInvalido();
            }

            // Os parênteses preservam categoria e tipo da expressão interna.
            ResultadoExpressao interna = parserExpressaoGeral(parser);

            if (interna.categoria == CategoriaExpressao::INVALIDA) {
                return resultadoInvalido();
            }

            if (!parserConsumir(parser, FECHA_PAR)) {
                return resultadoInvalido();
            }

            return interna;
        }

        default:
            parserErro(parser, "número, variável ou '('");
            return resultadoInvalido();
    }
}

// Aplica a regra semântica de uma operação já aceita pela sintaxe. Em caso de
// falha, o erro semântico já foi impresso.
static bool combinarTipos(
    Parser *parser,
    TipoSemantico (*regra)(
        Semantico *, const char *, TipoSemantico, TipoSemantico, int),
    const Token &operador,
    TipoSemantico esquerda,
    TipoSemantico direita,
    TipoSemantico *resultado
) {
    if (!semanticaAtiva(parser)) {
        *resultado = TipoSemantico::INVALIDO;
        return true;
    }

    *resultado = regra(
        parser->semantico, operador.lexema, esquerda, direita, operador.linha
    );

    if (*resultado == TipoSemantico::INVALIDO) {
        parser->erro = true;
        return false;
    }

    return true;
}

ResultadoExpressao parserProduto(Parser *parser) {
    ResultadoExpressao esquerda = parserPrimario(parser);

    if (esquerda.categoria == CategoriaExpressao::INVALIDA) {
        return resultadoInvalido();
    }

    while (parser->atual.tipo == OP_ARIT_MULT ||
           parser->atual.tipo == OP_ARIT_DIV) {

        if (esquerda.categoria != CategoriaExpressao::ARITMETICA) {
            parserErro(parser, "expressão aritmética");
            return resultadoInvalido();
        }

        Token operador = parser->atual;

        if (!parserAvancar(parser)) {
            return resultadoInvalido();
        }

        ResultadoExpressao direita = parserPrimario(parser);

        if (direita.categoria == CategoriaExpressao::INVALIDA) {
            return resultadoInvalido();
        }

        if (direita.categoria != CategoriaExpressao::ARITMETICA) {
            parserErro(parser, "operando aritmético depois de '*' ou '/'");
            return resultadoInvalido();
        }

        TipoSemantico tipo;

        if (!combinarTipos(parser, semanticoTipoAritmetico, operador,
                           esquerda.tipo, direita.tipo, &tipo)) {
            return resultadoInvalido();
        }

        esquerda = {CategoriaExpressao::ARITMETICA, tipo};
    }

    return esquerda;
}

ResultadoExpressao parserSoma(Parser *parser) {
    ResultadoExpressao esquerda = parserProduto(parser);

    if (esquerda.categoria == CategoriaExpressao::INVALIDA) {
        return resultadoInvalido();
    }

    while (parser->atual.tipo == OP_ARIT_SOMA ||
           parser->atual.tipo == OP_ARIT_SUB) {

        if (esquerda.categoria != CategoriaExpressao::ARITMETICA) {
            parserErro(parser, "expressão aritmética");
            return resultadoInvalido();
        }

        Token operador = parser->atual;

        if (!parserAvancar(parser)) {
            return resultadoInvalido();
        }

        ResultadoExpressao direita = parserProduto(parser);

        if (direita.categoria == CategoriaExpressao::INVALIDA) {
            return resultadoInvalido();
        }

        if (direita.categoria != CategoriaExpressao::ARITMETICA) {
            parserErro(parser, "operando aritmético depois de '+' ou '-'");
            return resultadoInvalido();
        }

        TipoSemantico tipo;

        if (!combinarTipos(parser, semanticoTipoAritmetico, operador,
                           esquerda.tipo, direita.tipo, &tipo)) {
            return resultadoInvalido();
        }

        esquerda = {CategoriaExpressao::ARITMETICA, tipo};
    }

    return esquerda;
}

ResultadoExpressao parserComparacao(Parser *parser) {
    ResultadoExpressao esquerda = parserSoma(parser);

    if (esquerda.categoria == CategoriaExpressao::INVALIDA) {
        return resultadoInvalido();
    }

    switch (parser->atual.tipo) {
        case OP_REL_MENOR:
        case OP_REL_MENOR_IGUAL:
        case OP_REL_MAIOR:
        case OP_REL_MAIOR_IGUAL:
        case OP_REL_IGUAL:
        case OP_REL_DIF:
            break;

        default:
            return esquerda;
    }

    if (esquerda.categoria != CategoriaExpressao::ARITMETICA) {
        parserErro(parser, "expressão aritmética");
        return resultadoInvalido();
    }

    Token operador = parser->atual;

    if (!parserOperadorRelacional(parser)) {
        return resultadoInvalido();
    }

    ResultadoExpressao direita = parserSoma(parser);

    if (direita.categoria == CategoriaExpressao::INVALIDA) {
        return resultadoInvalido();
    }

    if (direita.categoria != CategoriaExpressao::ARITMETICA) {
        parserErro(parser, "operando aritmético depois da comparação");
        return resultadoInvalido();
    }

    TipoSemantico tipo;

    if (!combinarTipos(parser, semanticoTipoComparacao, operador,
                       esquerda.tipo, direita.tipo, &tipo)) {
        return resultadoInvalido();
    }

    return {CategoriaExpressao::RELACIONAL, tipo};
}

ResultadoExpressao parserExpressaoGeral(Parser *parser) {
    ResultadoExpressao esquerda = parserComparacao(parser);

    if (esquerda.categoria == CategoriaExpressao::INVALIDA) {
        return resultadoInvalido();
    }

    while (parser->atual.tipo == OP_BOOL_E ||
           parser->atual.tipo == OP_BOOL_OU) {

        if (esquerda.categoria != CategoriaExpressao::RELACIONAL) {
            parserErro(parser, "condição (comparação)");
            return resultadoInvalido();
        }

        Token operador = parser->atual;

        if (!parserOperadorBooleano(parser)) {
            return resultadoInvalido();
        }

        ResultadoExpressao direita = parserComparacao(parser);

        if (direita.categoria == CategoriaExpressao::INVALIDA) {
            return resultadoInvalido();
        }

        if (direita.categoria != CategoriaExpressao::RELACIONAL) {
            parserErro(parser, "condição (comparação) depois de 'and' ou 'or'");
            return resultadoInvalido();
        }

        TipoSemantico tipo;

        if (!combinarTipos(parser, semanticoTipoBooleano, operador,
                           esquerda.tipo, direita.tipo, &tipo)) {
            return resultadoInvalido();
        }

        esquerda = {CategoriaExpressao::RELACIONAL, tipo};
    }

    return esquerda;
}
