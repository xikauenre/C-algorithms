#include <stdio.h>
#include <stdlib.h>
#include "src/functions.h"

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN system("cls")
#else
    #define CLEAR_SCREEN system("clear")
#endif

void printHeader() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                      АЛГОРИТМЫ И СТРУКТУРЫ                       ║\n");
    printf("║                          Лабораторные работы                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
}

void printMenu() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                             МЕНЮ                                 ║\n");
    printf("╠══════════════════════════════════════════════════════════════════╣\n");
    printf("║   ┌──────────────────────────────────────────────────────────┐   ║\n");
    printf("║   │  [1] Работа с файлами: подсветка unsigned               │   ║\n");
    printf("║   │  [2] Алгоритмы сортировки: сравнение производительности │   ║\n");
    printf("║   │  [3] Динамические структуры: связанные списки           │   ║\n");
    printf("║   │  [4] Деревья: AVL-дерево с русскими словами             │   ║\n");
    printf("║   │  [5] Теория графов: алгоритмы Беллмана и Флойда         │   ║\n");
    printf("║   └──────────────────────────────────────────────────────────┘   ║\n");
    printf("║                                                                  ║\n");
    printf("║   [0] Выход из программы                                         ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
    printf("\n   Выберите программу: ");
}

void printFooter() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║          Для продолжения нажмите ENTER...                        ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
}

void printProgramHeader(int num) {
    CLEAR_SCREEN;
    
    char* titles[] = {
        "ПОДСВЕТКА UNSIGNED В C-КОДЕ",
        "СРАВНЕНИЕ АЛГОРИТМОВ СОРТИРОВКИ", 
        "ДИНАМИЧЕСКИЕ СПИСКИ",
        "AVL-ДЕРЕВО С РУССКИМИ СЛОВАМИ",
        "АЛГОРИТМЫ БЕЛЛМАНА И ФЛОЙДА"
    };
    
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                        ПРОГРАММА №%d                             ║\n", num);
    printf("╠══════════════════════════════════════════════════════════════════╣\n");
    printf("║                    %-45s  ║\n", titles[num-1]);
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
}

void printExitScreen() {
    CLEAR_SCREEN;
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                  ║\n");
    printf("║               СПАСИБО ЗА ИСПОЛЬЗОВАНИЕ ПРОГРАММЫ!                ║\n");
    printf("║                                                                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int choice;
    
    while (1) {
        CLEAR_SCREEN;
        printHeader();
        printMenu();
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\n   Ошибка ввода! Введите число от 0 до 5.\n");
            printf("   Нажмите ENTER для продолжения...");
            clearInputBuffer();
            getchar();
            continue;
        }
        
        clearInputBuffer();
        
        if (choice == 0) {
            printExitScreen();
            break;
        }
        
        if (choice < 1 || choice > 5) {
            printf("\n   Неверный выбор! Введите число от 0 до 5.\n");
            printf("   Нажмите ENTER для продолжения...");
            getchar();
            continue;
        }
        
        printProgramHeader(choice);
        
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
        }
        
        printFooter();
        getchar();
    }
    
    return 0;
}