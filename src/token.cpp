#include "token.h"

// Converte o tipo interno para o nome exigido na saída do analisador.
const char *nomeTipoToken(TipoToken tipo) {
    switch (tipo) {
        case PC_DEC:              return "PCDec";
        case PC_PROG:              return "PCProg";
        case PC_INT:               return "PCInt";
        case PC_REAL:              return "PCReal";
        case PC_LER:               return "PCLer";
        case PC_IMPRIMIR:          return "PCImprimir";
        case PC_SE:                return "PCSe";
        case PC_SENAO:             return "PCSenao";
        case PC_ENTAO:             return "PCEntao";
        case PC_ENQTO:             return "PCEnqto";
        case PC_INI:               return "PCIni";
        case PC_FIM:               return "PCFim";

        case OP_ARIT_MULT:         return "OpAritMult";
        case OP_ARIT_DIV:          return "OpAritDiv";
        case OP_ARIT_SOMA:         return "OpAritSoma";
        case OP_ARIT_SUB:          return "OpAritSub";

        case OP_REL_MENOR:         return "OpRelMenor";
        case OP_REL_MENOR_IGUAL:   return "OpRelMenorIgual";
        case OP_REL_MAIOR:         return "OpRelMaior";
        case OP_REL_MAIOR_IGUAL:   return "OpRelMaiorIgual";
        case OP_REL_IGUAL:         return "OpRelIgual";
        case OP_REL_DIF:           return "OpRelDif";

        case OP_BOOL_E:            return "OpBoolE";
        case OP_BOOL_OU:           return "OpBoolOu";

        case ATRIB:                return "Atrib";
        case ABRE_PAR:             return "AbrePar";
        case FECHA_PAR:            return "FechaPar";
        case INI_DELIM:            return "IniDelim";
        case FIM_DELIM:            return "FimDelim";

        case VAR:                  return "Var";
        case NUM_INT:              return "NumInt";
        case NUM_REAL:             return "NumReal";
        case CADEIA:               return "Cadeia";

        case TOKEN_EOF:            return "EOF";
        case TOKEN_ERRO:           return "Erro";
        default:                   return "Desconhecido";
    }
}

// Descreve o token esperado para o usuário, no estilo "delimitador '['".
const char *descricaoTipoToken(TipoToken tipo) {
    switch (tipo) {
        case PC_DEC:              return "palavra-chave 'dec'";
        case PC_PROG:             return "palavra-chave 'prog'";
        case PC_INT:              return "palavra-chave 'integer'";
        case PC_REAL:             return "palavra-chave 'float'";
        case PC_LER:              return "palavra-chave 'read'";
        case PC_IMPRIMIR:         return "palavra-chave 'print'";
        case PC_SE:               return "palavra-chave 'if'";
        case PC_SENAO:            return "palavra-chave 'else'";
        case PC_ENTAO:            return "palavra-chave 'then'";
        case PC_ENQTO:            return "palavra-chave 'while'";
        case PC_INI:              return "palavra-chave 'start'";
        case PC_FIM:              return "palavra-chave 'end'";

        case OP_ARIT_MULT:        return "operador '*'";
        case OP_ARIT_DIV:         return "operador '/'";
        case OP_ARIT_SOMA:        return "operador '+'";
        case OP_ARIT_SUB:         return "operador '-'";

        case OP_REL_MENOR:        return "operador '<'";
        case OP_REL_MENOR_IGUAL:  return "operador '<='";
        case OP_REL_MAIOR:        return "operador '>'";
        case OP_REL_MAIOR_IGUAL:  return "operador '>='";
        case OP_REL_IGUAL:        return "operador '=='";
        case OP_REL_DIF:          return "operador '<>'";

        case OP_BOOL_E:           return "operador 'and'";
        case OP_BOOL_OU:          return "operador 'or'";

        case INI_DELIM:           return "delimitador '['";
        case FIM_DELIM:           return "delimitador ']'";
        case ATRIB:               return "atribuição '<<'";
        case ABRE_PAR:            return "parêntese '('";
        case FECHA_PAR:           return "parêntese ')'";

        case VAR:                 return "variável";
        case NUM_INT:             return "número inteiro";
        case NUM_REAL:            return "número real";
        case CADEIA:              return "cadeia";

        case TOKEN_EOF:           return "fim do arquivo";
        default:                  return "token inválido";
    }
}
