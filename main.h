#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>


int iskeyword(char buffer[]);
int isoperator(char ch);
int issymbol(char ch);
int number(char buffer[]);
int error_checking(char *buffer);
int error_checking_variables(char buffer[]);
void brace(char *filename);

#endif
