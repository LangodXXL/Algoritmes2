
#include "header.h"

int main() {
    printf("=== Дополнительные тесты ===\n");
    
    printf("\nBase 10 (должны быть конечные):\n");
    has_finite_representation(10, 3, 0.5, 0.25, 0.2);
    
    printf("\nBase 4 (должны быть конечные):\n");
    has_finite_representation(4, 2, 0.5, 0.25);
    
    printf("\nBase 3 (бесконечные для знаменателей с множителем 2):\n");
    has_finite_representation(3, 2, 0.5, 0.25);
    
    return 0;
}