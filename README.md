# Compilador GYH — Análises léxica, sintática e semântica

Disciplina: **Compiladores — UTFPR Apucarana**

Dupla: **Elder Nunes Gonçalves e Gabriel Oliveira de Jesus**

Etapa atual: **análises léxica, sintática e semântica implementadas e testadas — revisão cruzada e apresentação**

## Estado atual do projeto

- Analisadores léxico e sintático implementados manualmente em C++17.
- Linguagem baseada na gramática GYH repaginada.
- Parser descendente recursivo com reconhecimento de declarações, expressões, atribuições, entrada, saída, condições, repetições e blocos.
- Expressões organizadas por níveis de precedência, com suporte a parênteses aritméticos e relacionais.
- Análise semântica com tabela de símbolos, verificação de declarações e checagem de tipos (modo `--semantico`).
- Diagnósticos de erros léxicos, sintáticos e semânticos com número da linha.
- Suíte automatizada com 111 testes (9 léxicos, 57 sintáticos, 39 semânticos e 6 de múltiplos erros) e 2 testes unitários, executada com zero falhas.
- Revisão cruzada e preparação da apresentação em andamento.

## Documentação

- [Divisão das tarefas da etapa sintática](docs/TAREFAS-SINTATICO.md)
- [Gramática e implementação do analisador sintático](docs/SINTATICO.md)
- [Documentação histórica da AP1](docs/LEXICO-AP1.md)
- [Exemplo de fatorial na sintaxe repaginada](examples/sintatico/fatorial.gyh)
- [Regras e decisões da análise semântica](docs/SEMANTICO.md)

## Compilar e executar

Requisitos:

- g++ com suporte a C++17.
- GNU Make.
- Bash para executar os testes.

### Compilar

```bash
make
```

O executável gerado chama-se `lexer` e oferece os modos léxico, sintático e semântico.

### Análise léxica

Lista os tokens encontrados no arquivo:

```bash
./lexer tests/sintatico/validos/minimo.gyh
```

Também é possível usar o alvo `run`:

```bash
make run
```

Para escolher outro arquivo:

```bash
make run ARQUIVO=tests/sintatico/validos/fatorial.gyh
```

### Análise sintática

Verifica se o programa segue a gramática GYH:

```bash
./lexer tests/sintatico/validos/fatorial.gyh --sintatico
```

Quando o programa é válido, apresenta:

```text
Programa sintaticamente válido.
```

Ao encontrar um erro léxico ou sintático, apresenta o diagnóstico em `stderr` e termina com código 1. O sucesso retorna código 0.

O parser para no primeiro erro sintático, e o restante do arquivo é varrido para apontar os demais erros léxicos. Exemplo com um erro sintático e dois léxicos:

```text
Erro sintático na linha 2: esperado delimitador '[' antes de PCInt ("integer")
Erro Léxico na linha 9: Desconhecido "="
Erro Léxico na linha 12: Desconhecido "="
```

### Análise semântica

Além da sintaxe, verifica declarações e tipos:

```bash
./lexer tests/semantico/validos/divisao_em_real.gyh --semantico
```

Quando o programa é válido, apresenta:

```text
Programa semanticamente válido.
```

Os erros semânticos aparecem em `stderr`, com o formato `Erro semântico na linha N: descrição`, e o código de saída é 1. Exemplo:

```text
Erro semântico na linha 5: não é possível atribuir expressão do tipo real à variável 'X' do tipo inteiro
```

### Testes automatizados

```bash
make test
```

O alvo executa dois conjuntos de testes:

- **Unitários** (`tests/teste_semantico.cpp` e `tests/teste_semantico_tipos.cpp`): tabela de símbolos e regras de tipos.
- **Suíte por programas**, com 111 testes:
  - 9 léxicos em `tests/lexico/`.
  - 57 sintáticos em `tests/sintatico/`.
  - 39 semânticos em `tests/semantico/`.
  - 6 de múltiplos erros em `tests/multiplos_erros/`, que conferem a saída completa.

O executor (`tests/executar_testes.sh`) verifica aceitação de entradas válidas, rejeição de entradas inválidas, códigos de saída, tipo do erro, número da linha e trecho do diagnóstico.


### Limpar a compilação

```bash
make clean
```

## Linguagem GYH repaginada

| Elemento | AP1 — versão antiga | Gramática repaginada — versão atual |
|---|---|---|
| Seções | `:DEC`, `:PROG` | `[dec]`, `[prog]` |
| Declaração | `x:INT`, `y:REAL` | `X[integer]`, `Y[float]` |
| Variável | Começa com minúscula | Começa com maiúscula |
| Atribuição | `:=` | `<<` |
| Diferença | `!=` | `<>` |
| Booleanos | `E`, `OU` | `and`, `or` |
| Comandos | `LER`, `IMPRIMIR`, `SE`, `SENAO`, `ENTAO`, `ENQTO` | `read`, `print`, `if`, `else`, `then`, `while` |
| Bloco | `INI ... FIM` | `start ... end` |
| Repetição | Exemplos antigos sem `ENTAO` | `while ExpressaoRelacional then Comando` |

Os pontos e vírgulas usados para encerrar produções no PDF da gramática não são separadores dos programas GYH.

### Exemplo

```text
[dec]
X[integer]
[prog]
read X
X << X * 2
print X
```

## Organização atual do código

| Arquivo | Responsabilidade |
|---|---|
| `include/token.h` | Categorias de tokens e estrutura `Token` |
| `src/token.cpp` | Conversão dos tipos de tokens em nomes para exibição |
| `include/lexer.h` | Estado e interface do analisador léxico |
| `src/lexer.cpp` | Reconhecimento de palavras, números, símbolos, cadeias e comentários |
| `include/parser.h` | Estado e interface compartilhada do parser |
| `src/parser.cpp` | Controle dos tokens, diagnósticos, declarações, estrutura do programa e expressões |
| `src/parser_comandos.cpp` | Atribuição, entrada, saída, condições, repetições, blocos e lista de comandos |
| `include/semantico.h` | Tipos semânticos, tabela de símbolos e interface das regras |
| `src/semantico.cpp` | Tabela de símbolos, diagnósticos e regras de tipos |
| `src/main.cpp` | Argumentos, abertura do arquivo e seleção do modo de análise |
| `Makefile` | Compilação, execução, testes e limpeza |
| `tests/executar_testes.sh` | Executor dos testes léxicos, sintáticos e semânticos |

### Reconhecimento das expressões

| Função | Responsabilidade |
|---|---|
| `parserPrimario` | Números, variáveis (consultando a tabela de símbolos) e expressões entre parênteses |
| `parserProduto` | Multiplicação e divisão |
| `parserSoma` | Soma e subtração |
| `parserComparacao` | Comparações entre expressões aritméticas |
| `parserExpressaoGeral` | Combinações com `and` e `or` |
| `parserExpressaoAritmetica` | Exige resultado de categoria aritmética |
| `parserExpressaoRelacional` | Exige resultado de categoria relacional |

Cada função devolve um `ResultadoExpressao`, com a categoria sintática (aritmética ou relacional) e o tipo semântico. A organização por níveis preserva a precedência das operações. Os operadores `and` e `or` permanecem no mesmo nível, conforme a gramática.

## Divisão da etapa sintática

| ID | Responsável | Entrega | Situação |
|---|---|---|---|
| S01 | Gabriel | Adaptação do lexer à gramática repaginada | Implementada e integrada |
| S02 | Elder | Núcleo do parser, diagnósticos, programa e declarações | Implementada e integrada |
| S03 | Elder | Expressões aritméticas, relacionais e booleanas | Implementada e integrada |
| S04 | Gabriel | Comandos, blocos e lista de comandos | Implementada e integrada |
| S05 | Gabriel | Suíte léxica e sintática e executor | Implementada e executada |
| S06 | Elder | Integração da main, Makefile e documentação | Implementada e integrada |
| S07 | Ambos | Revisão cruzada e preparação da apresentação | Em andamento |

As expressões ficaram em `src/parser.cpp`, junto ao núcleo do parser. Os comandos foram implementados em `src/parser_comandos.cpp`.

### Requisitos da etapa sintática

- Parser implementado manualmente, sem geradores como ANTLR ou yacc.
- Primeira linha de `src/main.cpp` com nomes e RAs da dupla.
- Reconhecimento das construções da gramática repaginada.
- Mensagens de erro com descrição e número da linha.
- Verificação de EOF para garantir o reconhecimento completo da entrada.

## Análise semântica

A implementação segue os conceitos dos slides
[Conteúdo 06 — Análise Semântica](https://docs.google.com/presentation/d/19NGwm1E4w9uXxldfnLYw5RAFNKz1ye9RurFxEChlQ-4/edit).
Os slides não especificam todas as regras da GYH. As regras adotadas pela dupla estão em [docs/SEMANTICO.md](docs/SEMANTICO.md).

A análise ocorre durante o reconhecimento sintático, no modo `--semantico`. Os modos léxico e sintático não calculam tipos.

### O que é verificado

| Situação | Verificação |
|---|---|
| `X[integer]` | Registra nome, tipo e linha da declaração |
| Duas declarações do mesmo nome | Erro, com a linha da declaração anterior |
| `read X`, `print X` | X precisa estar declarada |
| `X << Y + 2` | X e Y precisam estar declaradas; o tipo da expressão é calculado e comparado ao de X |
| `if X < Y then ...` | Os operandos da comparação precisam ser numéricos |
| `and` / `or` | Exigem operandos lógicos |

Regras principais:

- Escopo global; um nome não pode ser declarado duas vezes.
- `+`, `-` e `*` resultam em real quando algum operando é real; `/` sempre resulta em real.
- `integer` só recebe inteiro; `float` recebe inteiro ou real. Não há conversão implícita de real para inteiro.
- Parênteses preservam o tipo da expressão interna.
- O parser termina no primeiro erro sintático ou semântico; os demais erros léxicos do arquivo ainda são apontados.

### Como funciona

- `semantico.h` / `semantico.cpp`: `Semantico` guarda um `std::unordered_map<std::string, Simbolo>` (nome, tipo e linha) e a flag de erro. As consultas usam `find` e nunca inserem nomes ausentes.
- Cada função de expressão do parser devolve um `ResultadoExpressao` com categoria sintática e tipo semântico.
- As regras de tipo são `semanticoTipoAritmetico`, `semanticoTipoComparacao`, `semanticoTipoBooleano` e `semanticoVerificarAtribuicao`.
- A linha de um erro de operação é a do operador; a de uma atribuição incompatível é a do `<<`.

As falhas das três funções de operador não ocorrem em programas reais, porque a sintaxe já rejeita operandos lógicos em contas e numéricos em `and`/`or`. O erro de tipos que um programa pode provocar é a atribuição incompatível. Os detalhes estão em [docs/SEMANTICO.md](docs/SEMANTICO.md).

### Divisão de trabalho

| ID | Responsável | Entrega | Situação |
|---|---|---|---|
| M01 | Ambos | Tipos, conversões, divisão, escopo e interfaces | Concluída (docs/SEMANTICO.md) |
| M02 | Elder | Tabela de símbolos e diagnósticos semânticos | Concluída |
| M03 | Elder | Registro de declarações e consulta nos pontos de uso | Concluída |
| M04 | Gabriel | Propagação de tipos e operações aritméticas, relacionais e booleanas | Concluída |
| M05 | Gabriel | Compatibilidade das atribuições e tipos das condições | Concluída |
| M06 | Elder | Modo semântico, main, Makefile e documentação | Concluída |
| M07 | Ambos | Testes, revisão e apresentação | Testes e roteiro concluídos; revisão cruzada em andamento |

### Validação

| Grupo | Cobertura |
|---|---|
| Declarações | Nome único, várias variáveis, nomes parecidos, duplicidade (inclusive três vezes e com tipo diferente) |
| Uso de nomes | Variável ausente em destino, expressão, `read`, `print`, `if` e `while`; diferença entre maiúsculas |
| Expressões | Literais, variáveis, parênteses, inteiros, reais e mistos |
| Atribuição | Tipos iguais, promoção de inteiro para real e rejeição de real para inteiro |
| Divisão | Sempre real, inclusive `4 / 2` |
| Condições | Comparações mistas e combinações com `and`/`or` |
| Diagnósticos | Linha e trecho da mensagem conferidos |
| Estado da análise | Testes unitários confirmam que análises reiniciam com tabela vazia |
| Regressão | Os 66 testes léxicos e sintáticos continuam passando |

### Critérios de conclusão da etapa semântica

- [x] Regras e conversões documentadas.
- [x] Interface compartilhada definida.
- [x] Tabela de símbolos implementada.
- [x] Declarações registradas e duplicidade tratada.
- [x] Variáveis consultadas em todos os pontos de uso.
- [x] Tipos propagados pelas expressões.
- [x] Operações e atribuições verificadas.
- [x] Diagnósticos semânticos implementados.
- [x] Modo semântico integrado à main.
- [x] Makefile atualizado.
- [x] Testes semânticos executados.
- [x] Testes anteriores continuam passando.
- [x] Documentação atualizada.
- [ ] Revisão cruzada e preparação da apresentação concluídas.

A detecção de variável não inicializada, a avaliação de valores e a geração de código não fazem parte do escopo implementado.

## Entrega

O pacote de entrega (`entrega_AP2_AP3.zip`) reúne os arquivos versionados: código-fonte (`src/`, `include/`), `Makefile`, testes, exemplos, autômatos e documentação. Não inclui o executável nem a pasta `build/`.

Para gerar o pacote a partir da versão commitada:

```bash
git archive --format=zip --prefix=Compilador/ -o entrega_AP2_AP3.zip HEAD
```

Para conferir antes de enviar, em uma pasta nova:

```bash
unzip entrega_AP2_AP3.zip && cd Compilador && make && make test
```

## Fluxo de trabalho da dupla

1. Atualizar a main antes de iniciar uma nova parte.
2. Criar uma branch para a tarefa.
3. Implementar e testar as alterações.
4. Abrir uma PR explicando as mudanças e a validação realizada.
5. O colega revisa antes da integração na main.

Exemplo para iniciar a tabela de símbolos:

```bash
git switch main
git pull --ff-only origin main
git switch -c feature/semantico-simbolos
```

Se a branch já existir:

```bash
git switch feature/semantico-simbolos
```

Branches sugeridas para a etapa semântica:

| Branch | Trabalho |
|---|---|
| `feature/semantico-simbolos` | Tabela, declarações e consultas |
| `feature/semantico-tipos` | Operações, condições e atribuições |
| `feature/semantico-integracao` | Integração dos módulos, execução e testes |
