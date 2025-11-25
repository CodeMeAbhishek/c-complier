#include <stdio.h>
#include <string.h>
#include "semantic.h"

int main(int argc, char *argv[]) {
    char filename[100];
    
    if (argc > 1) {
        strcpy(filename, argv[1]);
    } else {
        printf("Enter C file name: ");
        // scanf("%s", filename);
        strcpy(filename, "test_input.c");
        printf("%s\n", filename);
    }
    
    performSemanticAnalysis(filename);
    return 0;
}
