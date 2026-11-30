#include "codeTocamds.h"
#include <string.h>
#include <stdio.h>
#include <assert.h>

#ifndef compilerFUNC
#define compilerFUNC

struct bufferC
{
    unsigned char *machineCode;
    int sizeofCode;
    int len;
};

struct CompilerContext
{
    int lenCode;
    char comand1[100];
    char comand2[100];
    bufferC bufferCode;
    FILE* Codetxt;
    int* labels;
    int lenLabels;
};

int fromComandToNum(const char* comand, int secondIsNum);
int fromStrToNum(const char* str);
void addElementToArray(bufferC *buf, int el, int bytes);
void addCode(bufferC *buf, FILE* CodeTxt, char numArgs, int first, int second, int third);
void analizePUSH(CompilerContext* anal);
void analizePOP(CompilerContext* anal);
void analizeTwos(CompilerContext* anal);
void analizeONEs(CompilerContext* anal);

#endif