#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Node {
    char word[100];
    struct Node* left;
    struct Node* right;
    int height;
};

struct Trunk {
    struct Trunk* prev;
    char* str;
};

void showTrunks(struct Trunk* p) {
    if (p == NULL) return;
    showTrunks(p->prev);
    printf("%s", p->str);
}

void printTree(struct Node* root, struct Trunk* prev, int isLeft) {
    if (root == NULL) return;

    char* prev_str = "    ";
    struct Trunk* trunk = (struct Trunk*)malloc(sizeof(struct Trunk));
    trunk->prev = prev;
    trunk->str = prev_str;

    printTree(root->right, trunk, 1);

    if (!prev) {
        trunk->str = "---";
    }
    else if (isLeft) {
        trunk->str = ".---";
        prev_str = "   |";
    }
    else {
        trunk->str = "`---";
        prev->str = prev_str;
    }

    showTrunks(trunk);
    printf(" %s", root->word);
    
    int consonantCount = 0;
    char consonants[] = "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ";
    for (int i = 0; root->word[i] != '\0'; i++) {
        if (strchr(consonants, root->word[i]) != NULL) {
            consonantCount++;
        }
    }
    printf(" (%d согл.)", consonantCount);
    
    if (root->left == NULL && root->right == NULL) {
        printf(" [лист]");
    }
    printf("\n");

    if (prev) prev->str = prev_str;
    trunk->str = "   |";

    printTree(root->left, trunk, 0);
    free(trunk);
}

int height(struct Node* node) {
    if (node == NULL) return 0;
    return node->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

struct Node* create_node(const char* word) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->word, word);
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;
    return newNode;
}

struct Node* right_rotate(struct Node* y) {
    struct Node* x = y->left;
    struct Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

struct Node* left_rotate(struct Node* x) {
    struct Node* y = x->right;
    struct Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int get_balance(struct Node* node) {
    if (node == NULL) return 0;
    return height(node->left) - height(node->right);
}

struct Node* insert(struct Node* node, const char* word) {
    if (node == NULL) return create_node(word);

    if (strcmp(word, node->word) < 0)
        node->left = insert(node->left, word);
    else if (strcmp(word, node->word) > 0)
        node->right = insert(node->right, word);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = get_balance(node);

    if (balance > 1 && strcmp(word, node->left->word) < 0)
        return right_rotate(node);

    if (balance < -1 && strcmp(word, node->right->word) > 0)
        return left_rotate(node);

    if (balance > 1 && strcmp(word, node->left->word) > 0) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    if (balance < -1 && strcmp(word, node->right->word) < 0) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

int count_consonants(const char* word) {
    int count = 0;
    char consonants[] = "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ";
    for (int i = 0; word[i] != '\0'; i++) {
        if (strchr(consonants, word[i]) != NULL) {
            count++;
        }
    }
    return count;
}

struct Node* remove_even_consonant_leaves(struct Node* node) {
    if (node == NULL) return NULL;

    node->left = remove_even_consonant_leaves(node->left);
    node->right = remove_even_consonant_leaves(node->right);

    if (node->left == NULL && node->right == NULL) {
        int consonantCount = count_consonants(node->word);
        if (consonantCount % 2 == 0 && consonantCount > 0) {
            free(node);
            return NULL;
        }
    }

    return node;
}

void free_tree(struct Node* node) {
    if (node == NULL) return;
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

void run_program4(void) {
    char choice;
    int c; // для очистки буфера
    
    do {
        struct Node* root = NULL;
        char filename[256];
        
        printf("Введите имя файла: ");
        scanf("%255s", filename);
        
        // Очистка буфера
        while ((c = getchar()) != '\n' && c != EOF);

        FILE* file = fopen(filename, "r");
        if (file == NULL) {
            printf("Ошибка открытия файла!\n");
            continue;
        }

        char word[100];
        printf("\nЧтение слов из файла:\n");
        while (fgets(word, sizeof(word), file) != NULL) {
            word[strcspn(word, "\n")] = 0;
            
            if (strlen(word) > 0) {
                printf("Добавлено слово: %s\n", word);
                root = insert(root, word);
            }
        }
        fclose(file);
        
        printf("\nИСХОДНОЕ АВЛ-ДЕРЕВО\n");
        printTree(root, NULL, 0);
        
        root = remove_even_consonant_leaves(root);
        
        printf("\nДЕРЕВО ПОСЛЕ УДАЛЕНИЯ\n");
        printTree(root, NULL, 0);

        printf("\nИспользовать другой файл? (y/n): ");
        scanf(" %c", &choice);
        
        // Очистка буфера
        while ((c = getchar()) != '\n' && c != EOF);
        
        free_tree(root);
        
    } while (choice == 'y' || choice == 'Y');
}