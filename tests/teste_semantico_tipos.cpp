// Testes unitários das regras de tipos (semanticoTipo* e atribuição).
// Compilar: g++ -std=c++17 -Iinclude tests/teste_semantico_tipos.cpp src/semantico.cpp
#include <cassert>
#include <cstdio>

#include "semantico.h"

using T = TipoSemantico;

int main() {
    Semantico s;

    // + - *: promoção para real quando algum operando é real.
    const char *ops[] = {"+", "-", "*"};
    for (const char *op : ops) {
        semanticoInicializar(&s);
        assert(semanticoTipoAritmetico(&s, op, T::INTEIRO, T::INTEIRO, 1) == T::INTEIRO);
        assert(semanticoTipoAritmetico(&s, op, T::INTEIRO, T::REAL, 1) == T::REAL);
        assert(semanticoTipoAritmetico(&s, op, T::REAL, T::INTEIRO, 1) == T::REAL);
        assert(semanticoTipoAritmetico(&s, op, T::REAL, T::REAL, 1) == T::REAL);
        assert(!s.erro);
    }
    printf("[OK] + - * com inteiros, reais e mistos\n");

    // Divisão: sempre real, inclusive entre inteiros.
    semanticoInicializar(&s);
    assert(semanticoTipoAritmetico(&s, "/", T::INTEIRO, T::INTEIRO, 1) == T::REAL);
    assert(semanticoTipoAritmetico(&s, "/", T::INTEIRO, T::REAL, 1) == T::REAL);
    assert(semanticoTipoAritmetico(&s, "/", T::REAL, T::INTEIRO, 1) == T::REAL);
    assert(semanticoTipoAritmetico(&s, "/", T::REAL, T::REAL, 1) == T::REAL);
    assert(!s.erro);
    printf("[OK] divisão sempre real\n");

    // Operando lógico em conta aritmética é rejeitado.
    semanticoInicializar(&s);
    assert(semanticoTipoAritmetico(&s, "+", T::LOGICO, T::INTEIRO, 3) == T::INVALIDO);
    assert(s.erro);
    semanticoInicializar(&s);
    assert(semanticoTipoAritmetico(&s, "*", T::REAL, T::LOGICO, 3) == T::INVALIDO);
    assert(s.erro);
    printf("[OK] aritmética rejeita operando lógico\n");

    // Comparações: numéricos (mistos incluídos) dão lógico.
    semanticoInicializar(&s);
    const TipoSemantico num[] = {T::INTEIRO, T::REAL};
    for (TipoSemantico a : num)
        for (TipoSemantico b : num)
            assert(semanticoTipoComparacao(&s, "<", a, b, 1) == T::LOGICO);
    assert(!s.erro);
    assert(semanticoTipoComparacao(&s, "==", T::LOGICO, T::INTEIRO, 2) == T::INVALIDO);
    assert(s.erro);
    semanticoInicializar(&s);
    assert(semanticoTipoComparacao(&s, "<>", T::INTEIRO, T::LOGICO, 2) == T::INVALIDO);
    printf("[OK] comparações\n");

    // and/or: exigem dois lógicos.
    semanticoInicializar(&s);
    assert(semanticoTipoBooleano(&s, "and", T::LOGICO, T::LOGICO, 1) == T::LOGICO);
    assert(!s.erro);
    assert(semanticoTipoBooleano(&s, "or", T::INTEIRO, T::LOGICO, 1) == T::INVALIDO);
    assert(s.erro);
    semanticoInicializar(&s);
    assert(semanticoTipoBooleano(&s, "and", T::LOGICO, T::REAL, 1) == T::INVALIDO);
    printf("[OK] and/or\n");

    // Atribuição: inteiro só recebe inteiro; real recebe inteiro ou real.
    semanticoInicializar(&s);
    assert(semanticoVerificarAtribuicao(&s, "X", T::INTEIRO, T::INTEIRO, 1));
    assert(semanticoVerificarAtribuicao(&s, "X", T::REAL, T::INTEIRO, 1));
    assert(semanticoVerificarAtribuicao(&s, "X", T::REAL, T::REAL, 1));
    assert(!s.erro);
    assert(!semanticoVerificarAtribuicao(&s, "X", T::INTEIRO, T::REAL, 1));
    assert(s.erro);
    semanticoInicializar(&s);
    assert(!semanticoVerificarAtribuicao(&s, "X", T::REAL, T::LOGICO, 1));
    semanticoInicializar(&s);
    assert(!semanticoVerificarAtribuicao(&s, "X", T::INTEIRO, T::LOGICO, 1));
    printf("[OK] compatibilidade de atribuição\n");

    printf("Todos os testes de tipos passaram.\n");
    return 0;
}
