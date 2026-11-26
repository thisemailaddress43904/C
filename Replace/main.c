#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char* insertCharacterAtPosition(char * str, const int index, const char* charsToAdd) {
    char* strLeft = malloc(index*sizeof(char)+sizeof(char)*strlen(charsToAdd) + sizeof(char));
    char* strRight = malloc(strlen(str) - index*sizeof(char) + sizeof(char));
    char* newStr = malloc(sizeof(char) * strlen(str) + sizeof(char)*strlen(charsToAdd));

    strncpy(strLeft, str, index);
    strLeft[index] = 0;
    strcat(strLeft, charsToAdd);
    strLeft[index + strlen(charsToAdd)] = 0;
    //increment the position of str (which points to a character) upto index
    int sizeToIncrementStrPointerBy = sizeof(char)*index;
    str += sizeToIncrementStrPointerBy;

    strcpy(strRight, str);
    //strRight[index - (strlen(str) - index)] = 0;

    strcpy(newStr, strLeft);
    //strcat(newStr, charsToAdd);
    strcat(newStr, strRight);

    free(strLeft);
    free(strRight);

    return newStr;
}

char* removeCharacterAtPosition(char* str, int index) {
    size_t strLength = strlen(str);
    size_t newStrLength = -1;

    //set strLeft
    char* strLeft = malloc(sizeof(str[0]) * index + sizeof(str[0]));
    strncpy(strLeft, str, index);
    strLeft[index] = '\0';

    //increment the position of str (which points to a character) past index + 1
    int sizeToIncrementStrPointerBy = sizeof(str[0])*index + sizeof(str[0]);
    str += sizeToIncrementStrPointerBy;

    //create space for strRight
    char* strRight = malloc(sizeof(char) * strlen(str) + sizeof(char));

    //set strRight
    strcpy(strRight, str);

    //reallocate str
    int newStrLength2 = strlen(strLeft) + strlen(strRight);
    str = malloc(newStrLength2);

    strcpy(str, strLeft);
    strcat(str, strRight);

    newStrLength = strlen(str);

    free(strLeft);
    free(strRight);

    return str;
}

static bool isMatch(const char* str, const char* pattern) {

    if (strlen(str) != strlen(pattern)) {
        return false;
    }

    for (int index = 0; index < strlen(str); index++) {
        if (str[index] != pattern[index]) {
            return false;
        }
    }

    return true;
}

static char* replace(char* str, const char* strToReplace, const char* strToReplaceWith) {
    char* strCpy = str;

    int charCountDifferenceBetweenStrToReplaceWithAndStrToReplace = strlen(strToReplaceWith) - strlen(strToReplace);

    int strLengthUpdateable = strlen(str);
    bool updateStr = false;
    for (int index = 0; index < strLengthUpdateable; index++) {

        char* substring = calloc(strlen(strToReplace) + 1, sizeof(char));
        memcpy(substring, strCpy, sizeof(char) * strlen(strToReplace));
        substring[strlen(substring)] = '\0';
        updateStr = isMatch(substring, strToReplace);

        if (updateStr) {
            for (int index2 = 0; index2 < strlen(substring); index2++) {
                str = removeCharacterAtPosition(str, index);
            }
            str = insertCharacterAtPosition(str, index, strToReplaceWith);

            strLengthUpdateable = strlen(str);
            index += charCountDifferenceBetweenStrToReplaceWithAndStrToReplace;
        }
        strCpy++;
    }
    return str;
}

int main(void) {
    char* str = malloc(sizeof("AAbcAAbcAA"));
    strcpy(str, "AAbcAAbcAA");

    char* patternToFind = "b";
    char* patternToReplaceWith = "aa";

    str = replace(str, patternToFind, patternToReplaceWith);

    return 0;
}
