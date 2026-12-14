#include "tokenarr.h"
#include <stdbool.h>
#include <stdio.h>

struct Token tokenize(char **expr);

double Parse(TokenArray *arr);

double ParseExpr(TokenArray *arr);

double ParseTerm(TokenArray *arr);

double ParseFactor(TokenArray *arr);

double calculate(double left_op, const char *op, double right_op);

bool isNumber(unsigned char symbol);
