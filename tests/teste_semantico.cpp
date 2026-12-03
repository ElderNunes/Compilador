#include <cassert>
#include <cstdio>

#include "semantico.h"

int main() {
    Semantico semantico;
    semanticoInicializar(&semantico);

    // 1. A análise começa com tabela vazia e sem erros.
    assert(semantico.simbolos.empty());
    assert(!semantico.erro);
    printf("[OK] Inicialização\n");

    // 2. Cadastra X e confere os dados armazenados.
    bool cadastrou = semanticoDeclarar(
        &semantico, "X", TipoSemantico::INTEIRO, 2
    );
    assert(cadastrou);

    const Simbolo *simbolo = semanticoExigirDeclarada(
        &semantico, "X", 4
    );

    assert(simbolo != nullptr);
    assert(simbolo->nome == "X");
    assert(simbolo->tipo == TipoSemantico::INTEIRO);
    assert(simbolo->linhaDeclaracao == 2);
    printf("[OK] Cadastro e consulta\n");

    // 3. Buscar um nome ausente não insere nem gera erro.
    assert(semanticoBuscar(&semantico, "Y") == nullptr);
    assert(semantico.simbolos.size() == 1);
    assert(!semantico.erro);
    printf("[OK] Busca sem inserção\n");

    // 4. Rejeita duplicidade e preserva a declaração original.
    cadastrou = semanticoDeclarar(
        &semantico, "X", TipoSemantico::REAL, 5
    );

    assert(!cadastrou);
    assert(semantico.erro);

    simbolo = semanticoBuscar(&semantico, "X");
    assert(simbolo != nullptr);
    assert(simbolo->tipo == TipoSemantico::INTEIRO);
    assert(simbolo->linhaDeclaracao == 2);
    assert(semantico.simbolos.size() == 1);
    printf("[OK] Declaração duplicada rejeitada\n");

    // 5. Reinicializar remove os registros e limpa o erro.
    semanticoInicializar(&semantico);
    assert(semantico.simbolos.empty());
    assert(!semantico.erro);
    printf("[OK] Reinicialização\n");

    // 6. Exigir um nome ausente registra erro sem inseri-lo.
    simbolo = semanticoExigirDeclarada(&semantico, "Y", 8);

    assert(simbolo == nullptr);
    assert(semantico.erro);
    assert(semantico.simbolos.empty());
    printf("[OK] Variável não declarada rejeitada\n");

    printf("Todos os testes da tabela passaram.\n");
    return 0;
}