#include "util.h"

// Primitive helper utilities, clamping, and screen control
#include <cstring>
#include <iostream>
#include <cstdlib>

using namespace std;

int clampInt(int val, int minVal, int maxVal) {
return (val < minVal)?minVal:((val > maxVal)?maxVal : val);
}

void trimWhitespace(char* str) {
    if (str == nullptr) return;
    
    for (int i = (int)strlen(str) - 1; i >= 0; i--) {
        char c = str[i];
        if (c == '\n' || c == '\r' || c == ' ') 
            str[i] = '\0';
         else 
            break;
    }
}

bool stringEquals(const char* a, const char* b) {
    if (a ==nullptr || b== nullptr) 
	return false;
   
    return strcmp(a, b) == 0 ? true : false;
}

void printHeader(const char* title) {
    const char* line = "===========================================";
    cout << "\n" << line << "\n" << " " << title << "\n"<< line << "\n";
}

void clearScreen() {
    cout << "\033[2J\033[H";
}
