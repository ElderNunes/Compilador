// Gabriel Oliveira de Jesus (2614090) e Elder Nunes Gonçalves (2625288)

#include <cstdio>
#include <cstring>

#include "lexer.h"
#include "parser.h"
#include "token.h"
#include "semantico.h"

static void imprimirToken(const Token *t) {
    if (t->tipo == TOKEN_EOF) {
        printf("<EOF>\n");
        return;
    }

    printf("<%s,\"%s\">\n", nomeTipoToken(t->tipo), t->lexema);
}

int main(int argc, char *argv[]) {
    bool modoSintatico = false;
    bool modoSemantico = false;

    if (argc == 3)
    {
        if (strcmp(argv[2], "--sintatico") == 0)
        {
            modoSintatico = true;
        }
        else if (strcmp(argv[2], "--semantico") == 0)
        {
            modoSemantico = true;
        }
        else
        {
            fprintf(stderr, "Opção desconhecida: %s\n", argv[2]);
            return 1;
        }
    }
    else if (argc != 2)
    {
        fprintf(
            stderr,
            "Uso: %s <arquivo> [--sintatico|--semantico]\n",
            argv[0]);
        return 1;
    }

    FILE *fonte = fopen(argv[1], "r");

    if (!fonte) {
        fprintf(stderr, "Erro ao abrir '%s'\n", argv[1]);
        return 1;
    }

    Lexer lex;
    lexerInicializar(&lex, fonte);

    bool sucesso = true;

if (modoSintatico || modoSemantico) {
    Semantico semantico;
    Semantico *estadoSemantico = nullptr;

    if (modoSemantico) {
        semanticoInicializar(&semantico);
        estadoSemantico = &semantico;
    }

    Parser parser;
    parserInicializar(&parser, &lex, estadoSemantico);

    sucesso = parserPrograma(&parser);

    if (sucesso) {
        if (modoSemantico) {
            printf("Programa semanticamente válido.\n");
        } else {
            printf("Programa sintaticamente válido.\n");
        }
    } else {
        // O parser para no primeiro erro, mas o restante do arquivo ainda é
        // varrido para apontar os demais erros léxicos (o lexer os imprime).
        Token resto;

        do {
            resto = proximoToken(&lex);
        } while (resto.tipo != TOKEN_EOF);
    }
} else {
        Token t;

        do {
            t = proximoToken(&lex);

            if (t.tipo == TOKEN_ERRO) {
                sucesso = false;
                break;
            }

            imprimirToken(&t);
        } while (t.tipo != TOKEN_EOF);
    }

    fclose(fonte);
    return sucesso ? 0 : 1;
}