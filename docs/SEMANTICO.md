# Regras semânticas da linguagem GYH

## Referência e decisões da dupla

A análise semântica utiliza como referência os conceitos da apresentação
“Conteúdo 06 — Análise Semântica”, incluindo tabela de símbolos,
verificação de tipos e ações associadas às produções da gramática.

As regras específicas descritas neste documento foram adotadas pela
dupla Elder Nunes Gonçalves e Gabriel Oliveira de Jesus.

Elas orientam a implementação e os testes da etapa semântica.
As verificações descritas aqui estão implementadas e são executadas
pelo modo `--semantico`.

## Tipos

| Tipo semântico | Origem |
|---|---|
| `INTEIRO` | Literal inteiro ou variável declarada como `integer` |
| `REAL` | Literal real ou variável declarada como `float` |
| `LOGICO` | Resultado de comparação ou operação booleana |
| `INVALIDO` | Indicação interna de falha na análise |

A gramática permite declarar variáveis como `integer` ou `float`.
O tipo `LOGICO` é utilizado nos resultados das condições.

## Escopo e declarações

- Todas as variáveis possuem escopo global.
- As declarações ficam na seção `[dec]`.
- Blocos `start/end` agrupam comandos e não criam novos escopos.
- Uma variável deve ser declarada antes de ser utilizada.
- Declarar o mesmo nome duas vezes gera erro semântico, mesmo que
  as duas declarações utilizem o mesmo tipo.

Exemplo inválido por duplicidade:

```text
[dec]
X[integer]
X[float]
[prog]
read X
```

## Tabela de símbolos

Cada variável declarada terá um registro com:

- Nome.
- Tipo declarado.
- Linha da declaração.

A tabela será consultada quando uma variável aparecer:

- Como destino de atribuição.
- Dentro de uma expressão.
- Em `read`.
- Em `print`.
- Nas expressões usadas em condições.

A consulta de um nome ausente gera erro semântico.
Uma consulta não deve inserir automaticamente esse nome na tabela.

Cada nova análise começa com uma tabela vazia.

## Operações aritméticas

Os operadores aritméticos exigem operandos numéricos.

### Soma, subtração e multiplicação

As seguintes regras valem para `+`, `-` e `*`:

| Operando esquerdo | Operando direito | Tipo resultante |
|---|---|---|
| `INTEIRO` | `INTEIRO` | `INTEIRO` |
| `INTEIRO` | `REAL` | `REAL` |
| `REAL` | `INTEIRO` | `REAL` |
| `REAL` | `REAL` | `REAL` |

Quando um operando é real, o resultado é real.
Essa regra corresponde à promoção do operando inteiro para real.

Exemplos:

```text
2 + 3       → INTEIRO
2 + 3.5     → REAL
4.0 * 2     → REAL
7 - 1       → INTEIRO
```

### Divisão

A divisão sempre produz resultado do tipo `REAL`.

| Operando esquerdo | Operando direito | Tipo resultante |
|---|---|---|
| `INTEIRO` | `INTEIRO` | `REAL` |
| `INTEIRO` | `REAL` | `REAL` |
| `REAL` | `INTEIRO` | `REAL` |
| `REAL` | `REAL` | `REAL` |

Exemplos:

```text
5 / 2       → REAL
4 / 2       → REAL
5.0 / 2     → REAL
```

O tipo é determinado pelos operandos e pelo operador.
Mesmo uma divisão exata entre inteiros possui tipo `REAL`.

## Atribuições

O tipo da expressão deve ser compatível com o tipo da variável
de destino.

| Tipo do destino | Tipo da expressão | Resultado |
|---|---|---|
| `INTEIRO` | `INTEIRO` | Permitido |
| `INTEIRO` | `REAL` | Erro semântico |
| `REAL` | `INTEIRO` | Permitido, com promoção para real |
| `REAL` | `REAL` | Permitido |

Resultados lógicos não podem ser atribuídos às variáveis numéricas.
A gramática atual já exige uma expressão aritmética na atribuição.

Exemplo válido:

```text
[dec]
Y[float]
[prog]
Y << 2
```

Exemplo inválido por incompatibilidade de tipos:

```text
[dec]
X[integer]
[prog]
X << 2.5
```

A regra também se aplica a expressões:

```text
[dec]
X[integer]
[prog]
X << 5 / 2
```

O programa acima é semanticamente inválido porque a divisão
produz `REAL` e o destino é `INTEIRO`.

Nenhuma conversão implícita de real para inteiro será realizada.

## Comparações

Os operadores `<`, `<=`, `>`, `>=`, `==` e `<>` aceitam operandos
numéricos e produzem resultado do tipo `LOGICO`.

| Operando esquerdo | Operando direito | Tipo resultante |
|---|---|---|
| `INTEIRO` | `INTEIRO` | `LOGICO` |
| `INTEIRO` | `REAL` | `LOGICO` |
| `REAL` | `INTEIRO` | `LOGICO` |
| `REAL` | `REAL` | `LOGICO` |

Operandos mistos são compatíveis mediante promoção para real.

Exemplos:

```text
2 < 3       → LOGICO
2 < 3.5     → LOGICO
X == Y      → LOGICO, se X e Y forem variáveis numéricas declaradas
```

## Operações booleanas

Os operadores `and` e `or` exigem dois operandos do tipo `LOGICO`
e produzem resultado `LOGICO`.

| Operando esquerdo | Operando direito | Resultado |
|---|---|---|
| `LOGICO` | `LOGICO` | `LOGICO` |
| Qualquer outra combinação | | Inválida |

Exemplo válido:

```text
X > 0 and Y < 10
```

A estrutura sintática continua seguindo a gramática.
`and` e `or` pertencem ao mesmo nível de precedência.

## Condições

As condições de `if` e `while` devem possuir tipo `LOGICO`.

Exemplo válido:

```text
if X > 0 then print X
```

Uma expressão somente numérica não será interpretada como
verdadeira ou falsa:

```text
if X + 2 then print X
```

A rejeição dessa entrada já é feita pelo analisador sintático.
A implementação semântica manterá a exigência de resultado lógico.

## Entrada e saída

### Entrada

`read` exige uma variável declarada:

```text
read X
```

Nesta etapa, será verificada a existência da variável.
A análise não lê valores do usuário durante a compilação.

### Saída

`print` aceita uma variável declarada ou uma cadeia:

```text
print X
print "Resultado"
```

A cadeia é um argumento permitido de saída.
A gramática não permite declarar variáveis do tipo string.

## Parênteses e precedência

Os parênteses preservam o tipo da expressão interna.

A precedência sintática existente será mantida:

1. Expressões agrupadas por parênteses.
2. Multiplicação e divisão.
3. Soma e subtração.
4. Comparações.
5. Operações booleanas, com `and` e `or` no mesmo nível.

O tipo de cada resultado será propagado entre os níveis
durante o reconhecimento.

## Diagnósticos

A análise semântica termina no primeiro erro. Em seguida, o restante do arquivo é varrido para apontar os demais erros léxicos.

Formato adotado:

```text
Erro semântico na linha N: descrição
```

As mensagens devem identificar, conforme o caso:

- Nome utilizado sem declaração.
- Nome declarado novamente e linha da declaração anterior.
- Operador e tipos incompatíveis.
- Tipo do destino e tipo da expressão em uma atribuição.

A linha deve corresponder ao ponto que provocou a falha:

| Erro | Linha utilizada |
|---|---|
| Nome não declarado | Linha do uso |
| Declaração duplicada | Linha da nova declaração |
| Operação incompatível | Linha do operador |
| Atribuição incompatível | Linha do operador `<<` |

O programa não deve apresentar mensagem de sucesso após um erro.
O sucesso retorna código 0 e a falha retorna código 1.

## Limites desta etapa

A implementação verifica declarações e tipos.

A avaliação dos valores das expressões, detecção de divisão por
zero, verificação de inicialização e geração de código não fazem
parte do escopo implementado.

Essas funcionalidades poderão ser acrescentadas caso sejam
solicitadas pelo professor.

## Validação

Os testes semânticos deverão incluir:

- Declarações válidas e duplicadas.
- Variáveis ausentes em todos os pontos de uso.
- Operações entre inteiros, reais e operandos mistos.
- Divisão com resultado real.
- Atribuições compatíveis e incompatíveis.
- Comparações e operações booleanas.
- Expressões com parênteses.
- Diagnósticos com linhas e informações corretas.
- Análises independentes com tabelas inicialmente vazias.
- Execução dos 66 testes léxicos e sintáticos anteriores.

## Estado da validação

A suíte semântica (`tests/semantico/`) possui 39 programas: 15 válidos e
24 inválidos, com a linha e o trecho da mensagem conferidos. Os testes
unitários `tests/teste_semantico.cpp` (tabela de símbolos) e
`tests/teste_semantico_tipos.cpp` (regras de tipos) também são executados
por `make test`.

### Limite da checagem de operadores

O analisador sintático já impede operandos lógicos em contas aritméticas e
operandos numéricos em `and`/`or`, por meio da categoria da expressão.
Por isso, as falhas de `semanticoTipoAritmetico`, `semanticoTipoComparacao`
e `semanticoTipoBooleano` não ocorrem em programas reais. Elas funcionam
como proteção adicional e são verificadas pelos testes unitários. O erro de
tipos alcançável por um programa é a atribuição incompatível.