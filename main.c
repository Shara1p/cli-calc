#include "parser.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
