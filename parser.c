#include "parser.h"
#include <stdlib.h>

double Parse(TokenArray *arr) {
  double result = ParseExpr(arr);
  if (arr->data[arr->pos].type != END) {
    printf("%s\n", "Parsing went wrong");
    exit(1);
  }
  return result;
}

double ParseExpr(TokenArray *arr) {
  double left_op = ParseTerm(arr);
  const char *operator;
  while (arr->data[arr->pos].type == OPERATION &&
         ((arr->data[arr->pos].value[0] == '+') ||
          (arr->data[arr->pos].value[0] == '-'))) {
    operator = arr->data[arr->pos].value;
    (arr->pos)++;
    double right_op = ParseTerm(arr);
    left_op = calculate(left_op, operator, right_op);
  }
  return left_op;
}

double ParseTerm(TokenArray *arr) {
  double left_op = ParseFactor(arr);
  const char *operator;
  while (arr->data[arr->pos].type == OPERATION &&
         ((arr->data[arr->pos].value[0] == '*') ||
          (arr->data[arr->pos].value[0] == '/'))) {
    operator = arr->data[arr->pos].value;
    (arr->pos)++;
    double right_op = ParseFactor(arr);
    left_op = calculate(left_op, operator, right_op);
  }
  return left_op;
}

double ParseFactor(TokenArray *arr) {
  double number;
  if (arr->data[arr->pos].type == NUMBER) {
    number = arr->data[arr->pos].number;
    (arr->pos)++;
    return number;
  }
  if (arr->data[arr->pos].type == OPEN_BRACKET) {
    (arr->pos)++;
    double result = ParseExpr(arr);
    if (arr->data[arr->pos].type == CLOSE_BRACKET) {
      (arr->pos)++;
      return result;
    } else {
      printf("Expected CLOSE_BRACKET for position %zu\n",
             arr->data[arr->pos].position);
      exit(1);
    }
  }
  printf("Unexpected token '%c' at position %zu\n",
         arr->data[arr->pos].value ? arr->data[arr->pos].value[0] : '?',
         arr->data[arr->pos].position);
  exit(1);
}

struct Token
tokenize(char **expr) { // expr = 0x3000, *expr = ox2000, 0x2000 = 0x1000 (first
                        // char address), **expr = real first char

  char *start = *expr;
  while (**expr == ' ' || **expr == '\n' || **expr == '\t') {
    (*expr)++;
  }

  size_t position = (*expr - start);
  int digits = 0;
  const char *num_start = *expr;

  int number = 0;

  while (isNumber(**expr)) {
    number = number * 10 + (**expr - '0');
    (*expr)++;
    digits++;
  }

  size_t length = (size_t)(*expr - num_start);

  if (digits == 0) {
    switch (**expr) {
    case '+':
    case '-':
    case '*':
    case '/': {
      struct Token const token = {
          .type = OPERATION, .value = *expr, .position = position, .length = 1};
      (*expr)++;
      return token;
    }
    case '(': {
      struct Token const token = {.type = OPEN_BRACKET,
                                  .value = *expr,
                                  .position = position,
                                  .length = 1};
      (*expr)++;
      return token;
    }
    case ')': {
      struct Token const token = {.type = CLOSE_BRACKET,
                                  .value = *expr,
                                  .position = position,
                                  .length = 1};
      (*expr)++;
      return token;
    }
    case '\0': {
      struct Token const token = {.type = END,
                                  .value = NULL,
                                  .position = position,
                                  .length = 0}; // the end of string
      return token;
    }
    default: {
      struct Token const token = {
          .type = ERROR, .value = *expr, .position = position, .length = 1};
      (*expr)++;
      return token;
    }
    }
  } else {
    struct Token const token = {.type = NUMBER,
                                .position = position,
                                .value = num_start,
                                .number = number,
                                .length = length};
    return token;
  }
}

double calculate(double left_op, const char *op, double right_op) {
  switch (*op) {
  case '+':
    return left_op + right_op;
  case '-':
    return left_op - right_op;
  case '*':
    return left_op * right_op;
  case '/':
    if (right_op == 0) {
      printf("%s\n", "Division by zero!");
      exit(1);
    }
    return left_op / right_op;
  default:
    printf("%s\n", "Wrong operation, can only perform: *, +, -, /");
    exit(1);
  }
}

bool isNumber(unsigned char symbol) { return (symbol >= '0' && symbol <= '9'); }
