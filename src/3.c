#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    double data;
    struct node* next;
} Node;

void run_program3(void) {
    int n;
    printf("Введите количество чисел: ");
    scanf("%d", &n);
    
    // Очистка буфера
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    Node* first = NULL;
    Node* last = NULL;
    
    printf("Введите числа:\n");
    for(int i = 0; i < n; i++) {
        double num;
        scanf("%lf", &num);
        while ((c = getchar()) != '\n' && c != EOF);
        
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->data = num;
        new_node->next = NULL;
        
        if(first == NULL) {
            first = new_node;
            last = new_node;
        } else {
            last->next = new_node;
            last = new_node;
        }
    }
    
    Node* first2 = NULL;
    Node* last2 = NULL;
    Node* current = first;
    double max = first->data;
    
    while(current != NULL) {
        if(current->data > max) {
            max = current->data;
        }
        
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->data = max;
        new_node->next = NULL;
        
        if(first2 == NULL) {
            first2 = new_node;
            last2 = new_node;
        } else {
            last2->next = new_node;
            last2 = new_node;
        }
        
        current = current->next;
    }
    
    printf("\nИсходный: ");
    current = first;
    while(current != NULL) {
        printf("%.2f", current->data);
        if(current->next != NULL) printf(" -> ");
        current = current->next;
    }
    
    printf("\nНовый: ");
    current = first2;
    while(current != NULL) {
        printf("%.2f", current->data);
        if(current->next != NULL) printf(" -> ");
        current = current->next;
    }
    printf("\n");
    
    // Освобождение памяти
    current = first;
    while(current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    
    current = first2;
    while(current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
}