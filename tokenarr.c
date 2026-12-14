#include "tokenarr.h"
#include <stdio.h>
#include <stdlib.h>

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
