#include "header.h"
#include <math.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

bool is_finite_fraction(double fraction, int base) {
    if (fraction <= 0 || fraction >= 1 || base < 2) {
        return false;
    }
    
    long long denominator = 1000000000LL;
    long long numerator = (long long)(fraction * denominator + 0.5);
    
    if (numerator == 0) {
        return true;
    }
    
    long long g = gcd(numerator, denominator);
    numerator /= g;
    denominator /= g;
    
    if (denominator > INT_MAX) {
        return false;
    }
    
    int temp_denom = (int)denominator;
    int temp_base = base;
    
    for (int i = 2; i <= temp_base; i++) {
        if (temp_base % i == 0) {
            while (temp_base % i == 0) {
                temp_base /= i;
            }
            while (temp_denom % i == 0) {
                temp_denom /= i;
            }
        }
    }
    
    return temp_denom == 1;
}

void has_finite_representation(int base, int count, ...) {
    if (base < 2 || count <= 0) {
        return;
    }
    
    va_list args;
    va_start(args, count);
    
    for (int i = 0; i < count; i++) {
        double fraction = va_arg(args, double);
        
        if (fraction <= 0 || fraction >= 1) {
            printf("Дробь %f не в интервале (0,1)\n", fraction);
            continue;
        }
        
        if (is_finite_fraction(fraction, base)) {
            printf("Дробь %f имеет конечное представление в системе с основанием %d\n", fraction, base);
        } else {
            printf("Дробь %f имеет БЕСКОНЕЧНОЕ представление в системе с основанием %d\n", fraction, base);
        }
    }
    
    va_end(args);
}