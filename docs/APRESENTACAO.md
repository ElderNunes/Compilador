# Roteiro de demonstração e revisão cruzada

## Preparação

```bash
make clean && make
make test
```

`make test` roda os 2 testes unitários e a suíte de 111 programas. O resultado esperado é `111 testes, 0 falha(s)`.

## Demonstração (5 casos)

Todos usam o modo `--semantico`, que executa as três análises em sequência.

| # | Caso | Arquivo | Resultado esperado |
|---|---|---|---|
| 1 | Programa válido | `tests/semantico/validos/fatorial_tipado.gyh` | `Programa semanticamente válido.` (código 0) |
| 2 | Erro léxico | `tests/sintatico/invalidos/erro_lexico.gyh` | `Erro Léxico na linha 4: Desconhecido "_"` |
| 3 | Erro sintático | `tests/sintatico/invalidos/if_sem_then.gyh` | `Erro sintático na linha 4: esperado palavra-chave 'then' antes de PCImprimir ("print")` |
| 4 | Erro semântico | `tests/semantico/invalidos/int_recebe_divisao.gyh` | `Erro semântico na linha 5: não é possível atribuir expressão do tipo real à variável 'I' do tipo inteiro` |
| 5 | Três erros de uma vez (exemplo do slide) | `tests/multiplos_erros/slide_fatorial.gyh` | 1 erro sintático (linha 2) e 2 léxicos (linhas 9 e 12) |

```bash
./lexer tests/semantico/validos/fatorial_tipado.gyh --semantico
./lexer tests/sintatico/invalidos/erro_lexico.gyh --semantico
./lexer tests/sintatico/invalidos/if_sem_then.gyh --semantico
./lexer tests/semantico/invalidos/int_recebe_divisao.gyh --semantico
./lexer tests/multiplos_erros/slide_fatorial.gyh --sintatico
```

Para mostrar os tokens do modo léxico: `./lexer examples/sintatico/fatorial.gyh`.

Um bom contraste: o caso 4 é aceito em `--sintatico`, pois a sintaxe está correta. Só a semântica rejeita.

## Ordem do pipeline

1. `lexer.cpp` transforma o texto em tokens e para no primeiro erro léxico.
2. `parser.cpp` e `parser_comandos.cpp` reconhecem a gramática por descida recursiva.
3. No modo semântico, o mesmo parser consulta e preenche a tabela de símbolos (`semantico.cpp`) e calcula o tipo de cada expressão.

Não há uma terceira passada: a análise semântica acontece durante o reconhecimento sintático.

## Revisão cruzada: o que cada um precisa saber explicar

### Gabriel explica o código do Elder

- **Estado do parser** (`Parser`): token atual, flag de erro e ponteiro opcional para o estado semântico. Depois do primeiro erro, todas as funções devolvem `false` sem consumir mais tokens.
- **`parserErro`**: imprime uma única mensagem. Erro léxico não gera segunda mensagem sintática.
- **Declarações e programa**: `parserDeclaracao`, `parserListaDeclaracoes`, `parserPrograma`.
- **Dilema dos parênteses**: `(A+1) < B` e `(A<B)` começam igual. A solução é a categoria da expressão, sem voltar atrás.
- **Tabela de símbolos**: `unordered_map` com `find` (a consulta não insere), duplicidade, nome não declarado e `semanticoErro` imprimindo uma vez só.

### Elder explica o código do Gabriel

- **Lexer**: palavras reservadas minúsculas, variáveis iniciadas por maiúscula, `<<` e `<>`, `[` e `]`. Uma minúscula que não é reservada é erro léxico.
- **Comandos** (`parser_comandos.cpp`): lista de comandos, atribuição, `read`, `print`, `if/else`, `while` e blocos.
- **`else` mais próximo**: o `else` é consumido assim que aparece, então pertence ao `if` mais próximo.
- **`ResultadoExpressao`**: categoria sintática mais tipo semântico, calculado só no modo semântico.
- **Regras de tipo**: promoção para real, divisão sempre real, atribuição de real a inteiro rejeitada.
- **Linha dos erros**: operador para operações, `<<` para atribuições.
- **Executor de testes**: confere código de saída, tipo do erro, linha e trecho da mensagem.

## Perguntas que podem aparecer

| Pergunta | Resposta curta |
|---|---|
| O parser usa backtracking? | Não. A categoria da expressão decide entre aritmética e relacional. |
| A gramática é LL(1)? | Não afirmamos isso. O parser é descendente recursivo com um token de lookahead e a regra explícita de `else`. |
| Por que `4 / 2` não cabe em `integer`? | Pela regra adotada, a divisão sempre produz real e não há conversão implícita de real para inteiro. |
| Por que as funções de operador nunca falham em programa real? | A sintaxe já impede operando lógico em conta e numérico em `and`/`or`. As funções são defesa adicional, testadas em unidade. |
| O que não foi feito? | Variável não inicializada, avaliação de valores e geração de código. |
| Como os erros são mostrados? | Em `stderr`, com tipo, linha e descrição. O código de saída é 1. |
