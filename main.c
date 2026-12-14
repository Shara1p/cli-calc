#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum TokenType { NUMBER, OPERATION, OPEN_BRACKET, CLOSE_BRACKET, ERROR, END };

struct Token {
  enum TokenType type;
  const char *value;
  int number;
  size_t length;
  size_t position;
};

typedef struct {
  struct Token *data;
  size_t pos;
  size_t size;
  size_t capacity;
} TokenArray;

void push_back(TokenArray *arr, struct Token element);

void freeTokenArray(TokenArray *arr);

const char *getTokenElement(TokenArray *arr, int index);

double Parse(TokenArray *arr);

double ParseExpr(TokenArray *arr);

double ParseTerm(TokenArray *arr);

double ParseFactor(TokenArray *arr);

double calculate(double left_op, const char *operator, double right_op);

struct Token tokenize(char **expr);

bool isNumber(unsigned char);

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Expected expression");
    exit(1);
  }

  char *string = argv[1];
  char **ptrString = &string;

  TokenArray tokens;
  TokenArray *ptrTokens = &tokens;
  tokens.size = 0;
  tokens.pos = 0;
  tokens.capacity = 10;
  tokens.data = malloc(sizeof(struct Token) * tokens.capacity);
  if (!tokens.data) {
    printf("%s\n", "Memory allocation has failed");
    return 1;
  }

  while (1) {
    struct Token token = tokenize(ptrString);
    push_back(ptrTokens, token);
    if (token.type == ERROR || token.type == END) {
      break;
    }
  }

  double result = Parse(ptrTokens);

  printf("Result %f\n", result);

  freeTokenArray(ptrTokens);

  return 0;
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

bool isNumber(unsigned char symbol) { return (symbol >= '0' && symbol <= '9'); }

double calculate(double left_op, const char *operator, double right_op) {
  switch (*operator) {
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

void push_back(TokenArray *arr, struct Token element) {
  if (arr->size >= arr->capacity) {
    arr->capacity *= 2;
    arr->data = realloc(arr->data, arr->capacity * sizeof(struct Token));
    if (arr->data == NULL) {
      printf("Reallocation has failed\n");
      exit(1);
    }
  }
  arr->data[arr->size] = element;
  arr->size++;
}

void freeTokenArray(TokenArray *arr) { free(arr->data); }

const char *getTokenElement(TokenArray *arr, int index) {
  return arr->data[index].value;
}
