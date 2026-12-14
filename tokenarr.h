#include <stddef.h>

enum TokenType { NUMBER, OPERATION, OPEN_BRACKET, CLOSE_BRACKET, ERROR, END };

typedef struct {
  struct Token *data;
  size_t pos;
  size_t size;
  size_t capacity;
} TokenArray;

struct Token {
  enum TokenType type;
  const char *value;
  int number;
  size_t length;
  size_t position;
};

void push_back(TokenArray *arr, struct Token element);

void freeTokenArray(TokenArray *arr);

const char *getTokenElement(TokenArray *arr, int index);
