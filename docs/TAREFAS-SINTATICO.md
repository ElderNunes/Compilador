# Tarefas — 2ª avaliação

Divisão de trabalho da dupla Elder Nunes Gonçalves e
Gabriel Oliveira de Jesus.

| ID | Responsável | Entrega | Situação |
|---|---|---|---|
| S01 | Gabriel | Adaptação do lexer à gramática repaginada | Implementada e integrada |
| S02 | Elder | Estrutura do parser, controle dos tokens, erros, programa e declarações | Implementada e integrada |
| S03 | Elder | Expressões aritméticas, relacionais e booleanas, com precedência e parênteses | Implementada e integrada |
| S04 | Gabriel | Atribuição, entrada, saída, if/else, while, blocos e lista de comandos | Implementada e integrada |
| S05 | Gabriel | Testes léxicos e sintáticos e executor automatizado | Implementada; 66 testes passaram |
| S06 | Elder | Integração da main, compilação, alvo make test e atualização da documentação | Implementada e integrada, incluindo o modo semântico |
| S07 | Ambos | Revisão cruzada e preparação da apresentação | Roteiro em docs/APRESENTACAO.md; revisão cruzada em andamento |

As expressões foram implementadas em src/parser.cpp junto ao
núcleo do parser. Os comandos estão em src/parser_comandos.cpp.

## Validação realizada

- Projeto compilado sem erros ou warnings.
- Suíte executada com 66 testes e zero falhas.
- Fatorial aceito no modo sintático.
- Listagem de tokens conferida no modo léxico.

## Próximos passos

- Concluir a atualização da documentação e registrar as alterações no Git.
- Cada integrante revisar e explicar as funções implementadas pelo colega.
- Preparar uma demonstração com um programa válido, um erro léxico
  e um erro sintático.