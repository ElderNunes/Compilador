# Compilador GYH — Análise léxica e sintática

Disciplina: **Compiladores — UTFPR Apucarana**
Dupla: **Elder Nunes Gonçalves e Gabriel Oliveira de Jesus**
Etapa atual: **analisador sintático implementado e testado — análise semântica pendente**

## Estado atual do projeto

- Analisadores léxico e sintático implementados manualmente em C++17.
- Linguagem baseada na gramática GYH repaginada.
- Parser descendente recursivo com reconhecimento de declarações,
  expressões, atribuições, entrada, saída, condições, repetições e blocos.
- Expressões organizadas por níveis de precedência, com suporte
  a parênteses aritméticos e relacionais.
- Diagnósticos de erros léxicos e sintáticos com número da linha.
- Suíte automatizada com 66 testes, executada com zero falhas.
- Revisão da dupla e preparação da apresentação em andamento.

## Documentação da nova etapa

- [Divisão das tarefas e critérios de conclusão](docs/TAREFAS-SINTATICO.md)
- [Gramática, decisões e contrato entre módulos](docs/SINTATICO.md)
- [Documentação histórica da AP1](docs/LEXICO-AP1.md)
- [Exemplo de fatorial na sintaxe repaginada](examples/sintatico/fatorial.gyh)

## Compilar e executar

Requisitos: GNU Make, g++ com suporte a C++17 e Bash para os testes.

### Compilar

```bash
make
```

### Análise léxica

Lista os tokens encontrados no arquivo:

```bash
./lexer tests/sintatico/validos/minimo.gyh
```

Também é possível usar o alvo run:

```bash
make run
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

Ao encontrar um erro léxico ou sintático, apresenta o diagnóstico
em stderr e termina com código 1. O sucesso retorna código 0.

### Testes automatizados

```bash
make test
```

A suíte atual possui 66 testes léxicos e sintáticos. Ela verifica
aceitação de entradas válidas, rejeição de entradas inválidas,
códigos de saída e diagnósticos.

Os testes antigos em tests/textes_lexico/ foram preservados
como histórico da AP1. A suíte atual usa tests/lexico/ e
tests/sintatico/.

### Limpar a compilação

```bash
make clean
```

## Mudanças da linguagem

| Elemento | AP1 / implementação atual | Gramática repaginada |
|---|---|---|
| Seções | `:DEC`, `:PROG` | `[dec]`, `[prog]` |
| Declaração | `x:INT`, `y:REAL` | `X[integer]`, `Y[float]` |
| Variável | começa com minúscula | começa com maiúscula |
| Atribuição | `:=` | `<<` |
| Diferença | `!=` | `<>` |
| Booleanos | `E`, `OU` | `and`, `or` |
| Comandos | `LER`, `IMPRIMIR`, `SE`, `SENAO`, `ENTAO`, `ENQTO` | `read`, `print`, `if`, `else`, `then`, `while` |
| Bloco | `INI ... FIM` | `start ... end` |
| Repetição | exemplos antigos sem `ENTAO` | `while ExpressaoRelacional then Comando` |

Não misturar as versões nos testes. Os `;` usados para terminar produções no PDF não são tokens da linguagem.

## Fluxo de trabalho da dupla

Criar as branches a partir da `main` atual; a branch `develop` não foi encontrada no remoto durante esta revisão.

1. Integrar primeiro o contrato do parser e a adaptação léxica (tarefas S01/S02).
2. Elder e Gabriel implementam seus módulos em branches separadas conforme a tabela de tarefas.
3. Cada PR deve explicar o que mudou e incluir os resultados dos testes correspondentes. O colega revisa.
4. Antes da entrega, integrar na `main`, compilar e executar todos os testes sintáticos.

```bash
git switch main
git pull --ff-only
git switch -c feature/s01-lexer-repaginado
# implementar, testar e registrar as alterações
git add include/ src/ tests/ Makefile
git commit -m "feat: adapta lexer para gramatica repaginada"
git push -u origin feature/s01-lexer-repaginado
```

## Requisitos da entrega

- Parser escrito manualmente: o enunciado proíbe geradores como ANTLR e yacc.
- Proposta da dupla: descendente recursivo; ver as ressalvas de previsão de parênteses em `docs/SINTATICO.md`.
- Primeira linha do arquivo com `main`: comentário com os nomes da dupla. O cabeçalho atual começa com `/*`; ajustar para conter os nomes já na primeira linha.
- Mensagem de erro deve explicar o esperado e o encontrado e indicar a linha.
- Revisar os arquivos finais e garantir que ambos entendam a implementação para a apresentação.
