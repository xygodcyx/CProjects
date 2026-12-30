#include "stdio.h"
#include "string.h"

enum TOKEN_TYPE {
  TT_INTGER,
  TT_FLOAT,
  TT_ADD,
  TT_SUB,
  TT_MUL,
  TT_DIV,
  TT_LB,
  TT_RB,
  TT_EOF,
};

struct Token {
  char* literal;
  enum TOKEN_TYPE token_type;
};

enum EXPRESSION_TYPE { ET_EXPRESS, ET_TERM, ET_NUMBER };

enum OPERATOR_TYPE {
  OT_ADD,
  OT_SUB,
  OT_MUL,
  OT_DIV,
};

struct Expression {
  struct Token token;
  // enum EXPRESSION_TYPE type;
  char operator;
  struct Expression* left_expr;
  struct Expression* right_expr;
};

int g_token_index = 0;
char g_current_char;
char* source;

struct Token next_token();

void strcat_c(char* str, char c);

void parse() {
  struct Token token;
  struct Expression root;
  token = next_token();
}

void strcat_c(char* str, char c) {
  for (; *str; str++);  // note the terminating semicolon here.
  *str++ = c;
  *str++ = 0;
}

void get_intger(char* expr, char* intger) {
  while (g_current_char >= '0' && g_current_char <= '9') {
    strcat_c(intger, g_current_char);
    g_current_char = expr[g_token_index++];
  }
  g_token_index -= 1;
}

struct Token next_token() {
  struct Token token;
  g_current_char = source[g_token_index];
  while (g_current_char) {
    g_current_char = source[g_token_index++];
    if (g_current_char >= '0' && g_current_char <= '9') {
      // number
      char intger[256] = "";
      get_intger(source, intger);
      token.literal = intger;
      token.token_type = TT_INTGER;
      return token;
    } else if (g_current_char == '+') {
      // add
      token.literal = "+";
      token.token_type = TT_ADD;
      return token;
    } else if (g_current_char == '-') {
      // sub
      token.literal = "-";
      token.token_type = TT_SUB;
      return token;
    } else if (g_current_char == '*') {
      // mul
      token.literal = "*";
      token.token_type = TT_MUL;
      return token;
    } else if (g_current_char == '/') {
      // div
      token.literal = "/";
      token.token_type = TT_DIV;
      return token;
    } else if (g_current_char == '(') {
      // lb
      token.literal = "(";
      token.token_type = TT_LB;
      return token;
    } else if (g_current_char == ')') {
      // rb
      token.literal = ")";
      token.token_type = TT_RB;
      return token;
    } else if (g_current_char == EOF) {
      token.literal = "EOF";
      token.token_type = TT_EOF;
      return token;
    }
  }
  token.literal = "EOF";
  token.token_type = TT_EOF;
  return token;
}

int main(int argc, char* args[]) {
  if (argc <= 1) {
    return -1;
  }
  source = args[1];
  parse();
  return 0;
}
