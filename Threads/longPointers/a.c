//
// Created by Dan on 05/11/2026.
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

enum dataType {
    intPointer,
    floatPointer
} typedef dataType;

char* dataTypeToFormatSpecifier(dataType type) {
    switch (type) {
        case intPointer:
            return "%d";
        case floatPointer:
            return "%f";
        default:
            exit(2);
    }
}

struct LongPointer {
    int NumberOfItemsPointingToUnderlyingVariable;
    void* pointerToUnderlyingVariable;
    dataType dataType;
} typedef LongPointer;


void LongPointerBuilder(void* pointerToValue, const dataType type, LongPointer* longPointer) {
    longPointer = malloc(sizeof(LongPointer));

    longPointer->dataType = type;
    longPointer->pointerToUnderlyingVariable = pointerToValue;
    longPointer->NumberOfItemsPointingToUnderlyingVariable = 0;
}

char* typeToFormatSpecifier(dataType type) {
    switch (type) {
        case intPointer:
            return "%d";
        case floatPointer:
            return "%f";
        default:
            exit(3);
    }
}

void LongPointerPrinter(LongPointer *longPointer) {
    char arr[1000] = "Long pointer points to the memory address %p ";
    strcat(arr, "which points to the variable %p");
    strcat(arr, " which stores the value of ");
    strcat(arr, typeToFormatSpecifier(longPointer->dataType));

    strcat(arr, " which has %i pointers pointing to this LongPointer");
    printf(arr, &longPointer, longPointer->pointerToUnderlyingVariable, longPointer->pointerToUnderlyingVariable, longPointer->NumberOfItemsPointingToUnderlyingVariable);
}

int main(void) {
    int i = 6;
    LongPointer longPointer;
    LongPointerBuilder(&i, intPointer, &longPointer);

    LongPointerPrinter(&longPointer);
}


