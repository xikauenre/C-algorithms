#include <stdio.h>
#include <stdlib.h>
#include "src/functions.h"

int main(void) {
    int choice;
    
    while (1) {
        printf("\n=== Меню ===\n");
        printf("1. Подсветка unsigned\n");
        printf("2. Сортировки\n");
        printf("3. Списки\n");
        printf("4. AVL-дерево\n");
        printf("5. Графы\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        
        if (scanf("%d", &choice) != 1) {
            // Очищаем буфер прямо здесь
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        
        // Очищаем буфер после scanf
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        
        switch(choice) {
            case 1:
                run_program1();
                break;
            case 2:
                run_program2();
                break;
            case 3:
                run_program3();
                break;
            case 4:
                run_program4();
                break;
            case 5:
                run_program5();
                break;
            case 0:
                return 0;
            default:
                printf("Неверный выбор\n");
                continue;
        }
        
        printf("\nНажмите Enter для возврата в меню...");
        getchar();
    }
    
    return 0;
}