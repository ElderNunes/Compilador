# Compilador GYH — Análises léxica, sintática e semântica

Disciplina: **Compiladores — UTFPR Apucarana**

Dupla: **Elder Nunes Gonçalves e Gabriel Oliveira de Jesus**

Etapa atual: **analisador sintático implementado e testado — planejamento da análise semântica**

## Estado atual do projeto

- Analisadores léxico e sintático implementados manualmente em C++17.
- Linguagem baseada na gramática GYH repaginada.
- Parser descendente recursivo com reconhecimento de declarações, expressões, atribuições, entrada, saída, condições, repetições e blocos.
- Expressões organizadas por níveis de precedência, com suporte a parênteses aritméticos e relacionais.
- Diagnósticos de erros léxicos e sintáticos com número da linha.
- Suíte automatizada com 66 testes, executada com zero falhas.
- Análise semântica em planejamento.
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

O executável gerado chama-se `lexer` e oferece os modos léxico e sintático.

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

### Testes automatizados

```bash
make test
```

A suíte atual possui 66 testes:

- 9 testes léxicos.
- 57 testes sintáticos.

O executor verifica aceitação de entradas válidas, rejeição de entradas inválidas, códigos de saída e diagnósticos.

Os testes atuais estão em `tests/lexico/` e `tests/sintatico/`.

Os arquivos em `tests/textes_lexico/` foram preservados como histórico da AP1.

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
| `src/main.cpp` | Argumentos, abertura do arquivo e seleção do modo de análise |
| `Makefile` | Compilação, execução, testes e limpeza |
| `tests/executar_testes.sh` | Executor dos testes léxicos e sintáticos |

### Reconhecimento das expressões

| Função | Responsabilidade |
|---|---|
| `parserPrimario` | Números, variáveis e expressões entre parênteses |
| `parserProduto` | Multiplicação e divisão |
| `parserSoma` | Soma e subtração |
| `parserComparacao` | Comparações entre expressões aritméticas |
| `parserExpressaoGeral` | Combinações com `and` e `or` |
| `parserExpressaoAritmetica` | Exige resultado de categoria aritmética |
| `parserExpressaoRelacional` | Exige resultado de categoria relacional |

A organização por níveis preserva a precedência das operações. Os operadores `and` e `or` permanecem no mesmo nível, conforme a gramática.

## Divisão da etapa sintática

| ID | Responsável | Entrega | Situação |
|---|---|---|---|
| S01 | Gabriel | Adaptação do lexer à gramática repaginada | Implementada e integrada |
| S02 | Elder | Núcleo do parser, diagnósticos, programa e declarações | Implementada e integrada |
| S03 | Elder | Expressões aritméticas, relacionais e booleanas | Implementada e integrada |
| S04 | Gabriel | Comandos, blocos e lista de comandos | Implementada e integrada |
| S05 | Gabriel | Suíte léxica e sintática e executor | Implementada e executada |
| S06 | Elder | Integração da main, Makefile e documentação | Implementada, com documentação em atualização |
| S07 | Ambos | Revisão cruzada e preparação da apresentação | Em andamento |

As expressões ficaram em `src/parser.cpp`, junto ao núcleo do parser. Os comandos foram implementados em `src/parser_comandos.cpp`.

### Requisitos da etapa sintática

- Parser implementado manualmente, sem geradores como ANTLR ou yacc.
- Primeira linha de `src/main.cpp` com nomes e RAs da dupla.
- Reconhecimento das construções da gramática repaginada.
- Mensagens de erro com descrição e número da linha.
- Verificação de EOF para garantir o reconhecimento completo da entrada.

## Análise semântica — planejamento

A implementação será baseada nos conceitos apresentados nos slides
[Conteúdo 06 — Análise Semântica](https://docs.google.com/presentation/d/19NGwm1E4w9uXxldfnLYw5RAFNKz1ye9RurFxEChlQ-4/edit).

A etapa acrescentará uma tabela de símbolos e verificações de nomes e tipos ao analisador existente.

Todas as tarefas semânticas abaixo estão pendentes. A divisão de trabalho e as regras propostas são decisões de organização da dupla. Os slides não especificam todas as regras semânticas da GYH.

### Objetivo

| Situação | Verificação planejada |
|---|---|
| `X[integer]` | Registrar nome, tipo e linha da declaração |
| `read X` | Consultar se X foi declarada |
| `print X` | Consultar se X foi declarada |
| `X << Y + 2` | Consultar X e Y, determinar o tipo da expressão e conferir a atribuição |
| `if X < Y then print X` | Conferir os tipos dos operandos |
| Duas declarações de X | Verificar duplicidade conforme a regra definida para o escopo |

### Divisão de trabalho

| ID | Responsável | Entrega | Dependência |
|---|---|---|---|
| M01 | Ambos | Definir tipos, conversões, divisão, escopo e interfaces | Nenhuma |
| M02 | Elder | Implementar a tabela de símbolos e os diagnósticos semânticos | Contrato de M01 |
| M03 | Elder | Registrar declarações e consultar variáveis nos pontos de uso | M02 |
| M04 | Gabriel | Propagar tipos e verificar operações aritméticas, relacionais e booleanas | Política de M01 e interface de M02 |
| M05 | Gabriel | Verificar compatibilidade de atribuições e tipos das condições | M03 e M04 |
| M06 | Elder | Integrar modo semântico, main, Makefile e documentação | M02 a M05 |
| M07 | Ambos | Implementar testes, revisar o código e preparar a apresentação | M02 a M06 |

Elder prepara os testes de declaração, duplicidade e nomes não declarados.

Gabriel prepara os testes de operações, condições e atribuições.

Cada integrante revisa o código e os testes do colega.

### Estruturas propostas

Cada símbolo guardará:

- Nome da variável.
- Tipo declarado.
- Linha da declaração.

Estrutura proposta para armazenamento em C++17:

```cpp
std::unordered_map<std::string, Simbolo>
```

A chave será o nome da variável, e o valor será seu registro.

As consultas deverão usar uma operação como `find`, evitando inserir entradas para nomes ausentes.

Tipos semânticos propostos:

```cpp
enum class TipoSemantico {
    INTEIRO,
    REAL,
    LOGICO,
    INVALIDO
};
```

`LOGICO` representa resultados de condições. A gramática atual permite declarar variáveis dos tipos `integer` e `float`.

A `CategoriaExpressao` existente descreve a forma sintática da expressão. O tipo semântico acrescentará informações sobre os tipos de seus operandos e resultados.

### Arquivos planejados

| Arquivo | Responsabilidade |
|---|---|
| `include/semantico.h` | Tipos, registro de símbolo, estado semântico e interface |
| `src/semantico.cpp` | Tabela de símbolos, consultas, compatibilidade e erros |
| `include/parser.h` | Conexão entre parser e estado semântico e resultados das expressões |
| `src/parser.cpp` | Registro das declarações, consulta de variáveis e propagação de tipos |
| `src/parser_comandos.cpp` | Verificações semânticas dos comandos |
| `src/main.cpp` | Inicialização e seleção do modo semântico |
| `Makefile` | Compilação e execução dos testes |
| `tests/semantico/` | Programas válidos, inválidos e diagnósticos esperados |
| `tests/executar_testes.sh` | Integração da suíte semântica |

### Funções planejadas

| Função | Responsabilidade | Responsável |
|---|---|---|
| `semanticoInicializar` | Iniciar uma análise com tabela vazia e estado de erro limpo | Elder |
| `semanticoDeclarar` | Registrar nome, tipo e linha, verificando duplicidade | Elder |
| `semanticoBuscar` | Consultar um símbolo sem inserir nomes ausentes | Elder |
| `semanticoExigirDeclarada` | Diagnosticar uso de variável não declarada | Elder |
| `semanticoErro` | Apresentar diagnóstico e registrar falha | Elder |
| `semanticoTipoAritmetico` | Verificar operandos e determinar o tipo da operação | Gabriel |
| `semanticoTipoComparacao` | Verificar operandos e produzir tipo lógico | Gabriel |
| `semanticoTipoBooleano` | Exigir operandos lógicos em and/or | Gabriel |
| `semanticoVerificarAtribuicao` | Conferir compatibilidade entre destino e expressão | Gabriel |

Os nomes representam a interface inicial proposta. As assinaturas serão combinadas antes da integração.

### Regras a definir pela dupla

| Tema | Proposta ou pendência |
|---|---|
| Escopo | Proposta de tabela global, considerando as declarações em `[dec]` |
| Declarações duplicadas | Proposta de rejeitar um nome declarado duas vezes |
| Variável não declarada | Rejeitar uso em expressões, destino de atribuição, entrada e saída |
| Operações entre integer e float | Definir se haverá promoção de tipos ou exigência de tipos iguais |
| Atribuição entre tipos | Definir quais conversões serão permitidas |
| Divisão | Definir o tipo resultante para operandos inteiros, reais e mistos |
| Comparações | Definir a compatibilidade dos operandos numéricos |
| Inicialização | Verificação de uso antes de receber valor ainda sem requisito definido |
| Diagnósticos | Proposta de interromper no primeiro erro, indicando linha e descrição |

Antes de implementar as regras de compatibilidade, a dupla registrará exemplos aceitos e rejeitados para cada decisão.

### Sequência planejada da análise

1. A main inicializa o estado semântico e o conecta ao parser.
2. Uma declaração completa registra a variável e seu tipo.
3. O uso de uma variável consulta a tabela.
4. As funções de expressão propagam os tipos dos operandos.
5. As operações verificam compatibilidade e determinam o resultado.
6. A atribuição compara o tipo da expressão com o tipo do destino.
7. As falhas são propagadas até a main.

### Organização da implementação

1. Definir as regras e a interface compartilhada.
2. Implementar a tabela de símbolos.
3. Integrar declarações e consultas.
4. Implementar a propagação e a verificação de tipos.
5. Integrar os comandos e o modo semântico.
6. Executar os testes semânticos e os 66 testes anteriores.

Elder e Gabriel combinarão as alterações em `parser.cpp`, principalmente nas funções de expressão e em `parserPrimario`.

Elder centralizará as alterações na main e no Makefile.

Os modos léxico e sintático continuarão disponíveis. A checagem semântica será ativada no modo correspondente.

O comando futuro proposto será:

```bash
./lexer programa.gyh --semantico
```

Esse modo ainda será implementado.

### Validação planejada

| Grupo | Casos |
|---|---|
| Declarações | Nome único, múltiplas variáveis e duplicidade |
| Uso de nomes | Variável ausente em expressão, atribuição, read, print e condição |
| Expressões | Literais, variáveis, parênteses e combinações de tipos |
| Atribuição | Tipos iguais e conversões aceitas ou rejeitadas conforme M01 |
| Divisão | Operandos inteiros, reais e mistos conforme M01 |
| Condições | Comparações e combinações booleanas |
| Diagnósticos | Linha, nome da variável e tipos envolvidos quando aplicável |
| Estado da análise | Análises independentes iniciam com tabela vazia |
| Regressão | Os 66 testes léxicos e sintáticos continuam passando |

### Critérios de conclusão da etapa semântica

- [ ] Regras e conversões documentadas.
- [ ] Interface compartilhada definida.
- [ ] Tabela de símbolos implementada.
- [ ] Declarações registradas e duplicidade tratada.
- [ ] Variáveis consultadas em todos os pontos de uso.
- [ ] Tipos propagados pelas expressões.
- [ ] Operações e atribuições verificadas.
- [ ] Diagnósticos semânticos implementados.
- [ ] Modo semântico integrado à main.
- [ ] Makefile atualizado.
- [ ] Testes semânticos executados.
- [ ] Testes anteriores continuam passando.
- [ ] Documentação atualizada.
- [ ] Revisão cruzada e preparação da apresentação concluídas.

A detecção de variável não inicializada, avaliação de valores e geração de código serão avaliadas separadamente caso entrem no escopo solicitado pelo professor.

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

Antes de Gabriel iniciar a parte de tipos, a dupla combinará o contrato das estruturas e funções compartilhadas.