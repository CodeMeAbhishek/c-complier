#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define PI 3.14159

/* 
 * Detailed Test Program for Mini Compiler
 * Tests: Keywords, Loops, Conditionals, Functions, Arrays, Pointers
 */

// Global variable declarations
int global_counter = 0;
float global_sum = 0.0;

// Function declarations
int add(int a, int b);
float calculate_area(float radius);
void print_array(int arr[], int size);
char* reverse_string(char *str);

// Main function
int main() {
    // Variable declarations - different types
    int x = 10;
    int y = 20;
    int z;
    float temperature = 98.6;
    char grade = 'A';
    char name[50];
    
    // Arithmetic operations
    z = x + y;
    int difference = y - x;
    int product = x * y;
    int quotient = y / x;
    
    // Conditional statements - if-else
    if (x < y) {
        z = x + y;
    } else if (x == y) {
        z = x * y;
    } else {
        z = x - y;
    }
    
    // For loop - iteration
    int i;
    for (i = 0; i < 10; i++) {
        global_counter = global_counter + 1;
    }
    
    // While loop - conditional iteration
    int count = 0;
    while (count < 5) {
        count++;
    }
    
    // Do-while loop
    int num = 0;
    do {
        num = num + 1;
    } while (num < 3);
    
    // Array declaration and usage
    int numbers[5];
    numbers[0] = 10;
    numbers[1] = 20;
    numbers[2] = 30;
    numbers[3] = 40;
    numbers[4] = 50;
    
    // Nested loops
    int j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            z = i + j;
        }
    }
    
    // Switch statement
    int choice = 2;
    switch (choice) {
        case 1:
            x = 100;
            break;
        case 2:
            x = 200;
            break;
        case 3:
            x = 300;
            break;
        default:
            x = 0;
    }
    
    // Function calls
    int sum = add(x, y);
    float area = calculate_area(5.0);
    print_array(numbers, 5);
    
    // Pointer declarations
    int *ptr;
    ptr = &x;
    
    // Relational operators
    if (x > y) {
        z = 1;
    }
    
    if (x <= y) {
        z = 2;
    }
    
    if (x >= y) {
        z = 3;
    }
    
    if (x != y) {
        z = 4;
    }
    
    // Logical operators
    if (x > 0 && y > 0) {
        z = x + y;
    }
    
    // Continue and break in loops
    for (i = 0; i < 10; i++) {
        if (i == 5) {
            continue;
        }
        if (i == 8) {
            break;
        }
        count = count + i;
    }
    
    // Multiple variable declaration
    int a, b, c;
    a = 1;
    b = 2;
    c = 3;
    
    // Float operations
    float f1 = 10.5;
    float f2 = 20.3;
    float f3 = f1 + f2;
    
    // Character operations
    char ch1 = 'X';
    char ch2 = 'Y';
    
    // Increment and decrement operators
    x++;
    y--;
    ++z;
    --count;
    
    return 0;
}

// Function definitions

// Addition function
int add(int a, int b) {
    int result;
    result = a + b;
    return result;
}

// Calculate circle area
float calculate_area(float radius) {
    float area;
    area = PI * radius * radius;
    return area;
}

// Print array elements
void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        // Print each element
    }
    return;
}

// Reverse string function
char* reverse_string(char *str) {
    int length = 0;
    int i;
    char temp;
    
    // Calculate length
    while (str[length] != 0) {
        length++;
    }
    
    // Reverse the string
    for (i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
    
    return str;
}
