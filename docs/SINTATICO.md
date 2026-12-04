# Especificação de implementação — GYH repaginada

## Referências

O projeto utiliza a Gramática GYH-Repaginada para definir a sintaxe da linguagem e a Especificação da 2ª Avaliação para os requisitos de autoria, implementação manual e apresentação de erros.

Os exemplos da linguagem antiga presentes na especificação foram adaptados à gramática repaginada.

## Decisões da implementação

- Analisador sintático descendente recursivo, implementado manualmente em C++17.
- Reconhecimento completo da entrada, com verificação de EOF.
- Recursão à esquerda das expressões substituída por laços.
- Multiplicação e divisão têm precedência sobre soma e subtração.
- Operadores aritméticos do mesmo nível são reconhecidos em sequência da esquerda para a direita.
- `and` e `or` pertencem ao mesmo nível, conforme a gramática.
- `else` pertence ao `if` não pareado mais próximo.
- Listas de declarações, listas de comandos e blocos exigem pelo menos um elemento.
- Sinais unários, `print` de expressão e separador `;` não fazem parte da gramática.
- Comentários iniciados por `#` e o reconhecimento de cadeias foram mantidos do lexer anterior.
- O parser termina no primeiro erro sintático ou semântico. Em seguida, o restante do arquivo é varrido para apontar os demais erros léxicos.
- Verificação de declaração prévia e compatibilidade entre tipos não fazem parte desta etapa.
- O analisador verifica a estrutura dos programas, sem executar os comandos nem calcular resultados.

## Forma operacional das produções

Na notação abaixo, `{ X }` significa zero ou mais repetições e `[ X ]` representa opcionalidade. Colchetes entre aspas são símbolos literais da linguagem.

O EOF representa o fim do arquivo e é produzido pelo lexer. Ele não é escrito no programa GYH.

```ebnf
Programa = "[" "dec" "]" ListaDeclaracoes "[" "prog" "]" ListaComandos EOF ;

ListaDeclaracoes = Declaracao { Declaracao } ;

Declaracao = VAR "[" TipoVar "]" ;

TipoVar = "integer" | "float" ;

ExpressaoAritmetica =
    TermoAritmetico { ("+" | "-") TermoAritmetico } ;

TermoAritmetico =
    FatorAritmetico { ("*" | "/") FatorAritmetico } ;

FatorAritmetico =
    NUMINT | NUMREAL | VAR | "(" ExpressaoAritmetica ")" ;

ExpressaoRelacional =
    TermoRelacional { ("or" | "and") TermoRelacional } ;

TermoRelacional =
    ExpressaoAritmetica OP_REL ExpressaoAritmetica
    | "(" ExpressaoRelacional ")" ;

ListaComandos = Comando { Comando } ;

Comando =
    Atribuicao | Entrada | Saida
    | Condicao | Repeticao | SubAlgoritmo ;

Atribuicao = VAR "<<" ExpressaoAritmetica ;

Entrada = "read" VAR ;

Saida = "print" (VAR | CADEIA) ;

Condicao =
    "if" ExpressaoRelacional "then" Comando [ "else" Comando ] ;

Repeticao =
    "while" ExpressaoRelacional "then" Comando ;

SubAlgoritmo = "start" ListaComandos "end" ;

OP_REL = "<" | "<=" | ">" | ">=" | "==" | "<>" ;
```

Os pontos e vírgulas acima encerram as produções da notação EBNF. Eles não representam separadores nos programas GYH.

A associação do `else` ao `if` mais próximo é aplicada durante o reconhecimento do comando condicional.

## Reconhecimento das expressões

A implementação organiza as expressões nos seguintes níveis.

| Função | Responsabilidade |
|---|---|
| `parserExpressaoGeral` | Operadores booleanos `and` e `or` |
| `parserComparacao` | Operadores relacionais |
| `parserSoma` | Soma e subtração |
| `parserProduto` | Multiplicação e divisão |
| `parserPrimario` | Números, variáveis e expressões entre parênteses |

Cada nível chama o seguinte para reconhecer seus operandos. Essa organização preserva a precedência dos operadores.

Por exemplo, em `X + 4 * 2`, `parserProduto` reconhece `4 * 2` dentro do segundo operando de `parserSoma`.

### Categorias sintáticas

As funções internas retornam uma categoria que descreve a estrutura reconhecida.

```cpp
enum class CategoriaExpressao {
    ARITMETICA,
    RELACIONAL,
    INVALIDA
};
```

| Categoria | Significado |
|---|---|
| `ARITMETICA` | Número, variável ou expressão aritmética |
| `RELACIONAL` | Comparação ou combinação booleana de condições |
| `INVALIDA` | Falha durante o reconhecimento |

Essas categorias descrevem a forma da expressão. Elas não representam os tipos declarados das variáveis, como `integer` e `float`.

As operações aritméticas e comparações exigem operandos aritméticos. Os operadores booleanos exigem operandos relacionais.

### Tratamento dos parênteses

A gramática permite tanto expressões aritméticas quanto condições entre parênteses.

```text
if (A + 1) < B then print A
if (A < B) then print A
if ((A + 1) < B and (C > D)) then print A
if ((A + 1)) < B then print A
if A < (B + C) then print A
```

Ao encontrar `(`, `parserPrimario` chama `parserExpressaoGeral`, exige `)` e preserva a categoria da expressão interna.

Os níveis seguintes verificam se essa categoria é permitida na operação encontrada. Isso permite rejeitar construções como:

```text
(A < B) + C
A and B
```

Uma comparação reconhece um único operador relacional entre duas expressões aritméticas. Assim, `A < B < C` deixa um operador excedente e é rejeitado pelo reconhecimento do contexto.

A implementação utiliza o token atual para decidir os próximos passos e avança sem retroceder a leitura. A organização adotada não constitui uma demonstração formal de que a gramática original completa seja LL(1).

### Funções de entrada das expressões

- `parserExpressaoAritmetica` chama o reconhecimento geral e exige categoria `ARITMETICA`. É utilizada nas atribuições.
- `parserExpressaoRelacional` chama o reconhecimento geral e exige categoria `RELACIONAL`. É utilizada nas condições de `if` e `while`.

## Organização da implementação

| Arquivo | Responsabilidade |
|---|---|
| `include/token.h` | Tipos de tokens e estrutura `Token` |
| `src/token.cpp` | Conversão dos tipos de tokens em nomes |
| `include/lexer.h` | Estrutura e interface do lexer |
| `src/lexer.cpp` | Reconhecimento dos lexemas, comentários e erros léxicos |
| `include/parser.h` | Estrutura e interface compartilhada do parser |
| `src/parser.cpp` | Núcleo, declarações, programa e expressões |
| `src/parser_comandos.cpp` | Comandos, listas de comandos e blocos |
| `src/main.cpp` | Leitura dos argumentos, abertura do arquivo e seleção do modo |
| `Makefile` | Compilação e execução dos testes |
| `tests/executar_testes.sh` | Executor da suíte léxica e sintática |

Os nomes internos dos tokens foram reaproveitados. Por exemplo, `PC_LER` corresponde ao lexema `read` e `PC_REAL` corresponde a `float`.

Os colchetes são representados por `INI_DELIM` e `FIM_DELIM`.

## Estado do parser

```cpp
struct Parser {
    Lexer *lexer;
    Token atual;
    bool erro;
};
```

| Campo | Função |
|---|---|
| `lexer` | Acesso ao analisador léxico para solicitar tokens |
| `atual` | Token que está sendo examinado |
| `erro` | Indica se a análise encontrou uma falha |

### Operações básicas

- `parserInicializar` conecta o parser ao lexer, inicia o estado e carrega o primeiro token.
- `parserAvancar` solicita o próximo token e registra falha se receber `TOKEN_ERRO`.
- `parserConsumir` confere o tipo esperado e avança quando há correspondência. Ao reconhecer EOF esperado, retorna sucesso sem solicitar outro token.
- `parserErro` apresenta o diagnóstico e marca o estado de erro.

As funções de reconhecimento retornam `bool` ou `CategoriaExpressao`, conforme sua responsabilidade. Após um erro, a falha é propagada sem continuar consumindo tokens.

## Declarações e estrutura do programa

- `parserTipoVar` aceita `integer` ou `float`.
- `parserDeclaracao` reconhece `VAR "[" TipoVar "]"`.
- `parserListaDeclaracoes` exige uma declaração e reconhece outras enquanto o token atual for `VAR`.
- `parserPrograma` confere `[dec]`, declarações, `[prog]`, comandos e EOF.

A exigência de EOF garante que não restem tokens fora da estrutura reconhecida.

## Comandos e blocos

- `parserListaComandos` exige um comando inicial e continua enquanto o token atual puder iniciar outro comando.
- `parserComando` seleciona o reconhecimento adequado pelo token atual.
- `parserAtribuicao` reconhece variável, `<<` e expressão aritmética.
- `parserEntrada` reconhece `read` seguido de variável.
- `parserSaida` reconhece `print` seguido de variável ou cadeia.
- `parserCondicao` reconhece `if`, condição, `then`, comando e um possível `else` com comando.
- `parserRepeticao` reconhece `while`, condição, `then` e comando.
- `parserSubAlgoritmo` reconhece `start`, lista não vazia de comandos e `end`.

Os ramos de `if` e o corpo de `while` contêm um comando. Para agrupar vários comandos, utiliza-se `start ... end`.

O fechamento da lista é conferido por quem a chamou. O bloco exige `end`, enquanto o programa exige EOF.

## Diagnósticos

O formato dos erros sintáticos é:

```text
Erro sintático na linha N: esperado <descrição> antes de <Tipo> ("lexema")
```

A descrição nomeia o elemento esperado, como `delimitador '['`, `palavra-chave 'then'` ou `variável`. O tipo é o nome da categoria do token encontrado, como `PCInt` ou `OpAritSoma`. Quando o arquivo termina antes do elemento esperado, a mensagem diz `antes do fim do arquivo`.

Exemplo:

```text
Erro sintático na linha 2: esperado delimitador '[' antes de PCInt ("integer")
```

O formato dos erros léxicos é:

```text
Erro Léxico na linha N: Desconhecido "lexema"
```

### Vários erros em uma execução

O lexer apresenta o erro léxico e retorna `TOKEN_ERRO`. O parser propaga essa falha, evitando um segundo diagnóstico sintático para o mesmo erro.

O parser não tenta recuperar-se de um erro sintático, pois continuar a partir de uma entrada incompleta geraria diagnósticos em cascata. Depois da falha, o programa varre o restante do arquivo e apresenta os erros léxicos que ainda existirem. Assim, um arquivo com um erro sintático e dois léxicos produz três mensagens, em ordem de linha. A suíte `tests/multiplos_erros/` confere a saída completa desses casos.

Um erro sintático posterior a um erro léxico não é apontado, porque o token inválido interrompe o reconhecimento.

O número apresentado corresponde à linha do token encontrado. Quando falta um elemento antes do fim do arquivo, o diagnóstico utiliza a posição de EOF.

## Compilação e execução

Requisitos:

- g++ com suporte a C++17.
- GNU Make.
- Bash para executar a suíte de testes.

### Compilar

```bash
make
```

### Análise léxica

```bash
./lexer tests/sintatico/validos/minimo.gyh
```

Esse modo lista os tokens encontrados.

O alvo `run` também executa a análise léxica:

```bash
make run
make run ARQUIVO=tests/sintatico/validos/fatorial.gyh
```

### Análise sintática

```bash
./lexer tests/sintatico/validos/fatorial.gyh --sintatico
```

Quando o programa é válido, apresenta:

```text
Programa sintaticamente válido.
```

O sucesso retorna código 0. Erros de análise, argumentos ou abertura do arquivo retornam código 1.

### Testes automatizados

```bash
make test
```

### Limpar a compilação

```bash
make clean
```

## Validação realizada

A suíte léxica e sintática contém 66 testes (a suíte completa, com a semântica, é descrita no README):

- 9 testes léxicos.
- 57 testes sintáticos.

A execução verificada terminou com 66 testes e zero falhas. A compilação também terminou sem erros ou warnings.

O executor verifica:

- Aceitação das entradas válidas.
- Rejeição das entradas inválidas.
- Códigos de saída.
- Ausência de mensagens em stderr para entradas válidas.
- Tipo de erro, número da linha e trecho esperado do diagnóstico.
- Um único diagnóstico por entrada inválida.
- Ausência de mensagem de sucesso após erro.

Os testes atuais estão em `tests/lexico/`, `tests/sintatico/` e `tests/semantico/`.

### Cobertura dos casos

| Grupo | Casos incluídos |
|---|---|
| Estrutura | Programa mínimo, múltiplas declarações, seções ausentes, listas vazias e token excedente |
| Aritmética | Operadores, parênteses, operando ausente e sinal unário inválido |
| Relações | Operadores relacionais, booleanos, agrupamentos e comparação encadeada inválida |
| Atribuição | Expressões aritméticas, ausência de `<<` e comparação em posição inválida |
| Entrada e saída | Variáveis, cadeias e operandos inválidos para `read` e `print` |
| Controle | Condicionais, associação de `else`, repetições, blocos aninhados e fechamentos ausentes |
| Léxico | Símbolos novos, sintaxe antiga inválida, caracteres desconhecidos e cadeia sem fechamento |
| Diagnósticos | Retornos, mensagens, linhas e propagação de erros léxicos |

## Checklist final

- [x] Lexer adaptado à gramática repaginada.
- [x] Testes da AP1 preservados como históricos.
- [x] Parser implementado manualmente.
- [x] Núcleo, declarações, expressões e comandos integrados.
- [x] Makefile compila todos os módulos e executa a suíte atual.
- [x] Suíte executada com 66 testes e zero falhas.
- [x] Primeira linha da main contém nomes e RAs da dupla.
- [ ] Concluir a conferência da documentação e registrar as alterações no Git.
- [ ] Concluir a revisão cruzada da dupla.
- [ ] Preparar a demonstração e a explicação para a apresentação.