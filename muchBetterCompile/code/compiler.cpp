#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "oneginLib.h"
#include "compilerFunc.h"



void complile(CompilerContext* compStruct, const char* nameFileWithCode)
{
    compStruct->lenCode = 0;
    compStruct->bufferCode.len = 0;
    char* indexOfstr[maxTextSize] = {};
    
    FILE* codeBin = fopen("CodeBin.bin", "wb");
    int numberOfStr = readFromFile(nameFileWithCode, indexOfstr);

    int numberOfScnaf = 0;

    compStruct->Codetxt = fopen("Code.txt", "w");

    for (int i = 0; i < numberOfStr; i++)
    {
        numberOfScnaf = sscanf(indexOfstr[i], "%s %s", compStruct->comand1, compStruct->comand2);
        
        if (strcmp(compStruct->comand1, "PUSH") == 0)
        {
            analizePUSH(compStruct);
        }
        else if (strcmp(compStruct->comand1, "POP") == 0)
        {
            analizePOP(compStruct);
        }
        else if (numberOfScnaf == 2)
        {
            analizeTwos(compStruct);
        }
        else
        {
            analizeONEs(compStruct);
        }
        //printf("%s %s %d\n", comand, comand2, lenCode);
    }
    fwrite(compStruct->bufferCode.machineCode, 1, compStruct->bufferCode.len, codeBin);
    free(compStruct->bufferCode.machineCode);
    fclose(codeBin);
    fclose(compStruct->Codetxt);
}

int main(int argc, char** argv)
{
    if (argc == 2)
    {
        CompilerContext compStruct = {};
        compStruct.lenLabels = 2;
        compStruct.labels = (int*)calloc(compStruct.lenLabels, 4);
        compStruct.lenCode = 0;
        

        compStruct.bufferCode.sizeofCode = 10000;
        compStruct.bufferCode.machineCode = (unsigned char*)calloc(compStruct.bufferCode.sizeofCode, 1);

        complile(&compStruct, argv[1]);
        complile(&compStruct, argv[1]);
    }
    else
    {
        printf("Bad start");
    }
}

