#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int L[n1], R[n2];
    
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int is_sorted(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        if (arr[i] > arr[i+1]) return 0;
    }
    return 1;
}

void print_array(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n && i < 20; i++) {
        printf("%d", arr[i]);
        if (i < n-1 && i < 19) printf(", ");
    }
    if (n > 20) printf(", ...");
    printf("]\n");
}

int read_from_file(int arr[], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file '%s'\n", filename);
        return 0;
    }
    
    int n = 0;
    while (fscanf(file, "%d", &arr[n]) == 1 && n < MAX_SIZE) {
        n++;
    }
    fclose(file);
    printf("Read %d elements from %s\n", n, filename);
    return n;
}

void write_to_file(int arr[], int n, const char* filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not create file '%s'\n", filename);
        return;
    }
    
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d ", arr[i]);
        if ((i + 1) % 10 == 0) fprintf(file, "\n");
    }
    fclose(file);
    printf("Array written to %s\n", filename);
}

void generate_random_array(int arr[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }
}

void print_menu(void) {
    printf("\n=== Sorting Algorithms ===\n");
    printf("1. Bubble Sort\n");
    printf("2. Merge Sort\n");
    printf("3. Test both algorithms\n");
    printf("4. Generate test data\n");
    printf("5. Exit\n");
    printf("Choice: ");
}

void benchmark_sort(int arr[], int n, int algorithm, int result[]) {
    for (int i = 0; i < n; i++) {
        result[i] = arr[i];
    }
    
    clock_t start = clock();
    
    if (algorithm == 1) {
        bubble_sort(result, n);
    } else {
        merge_sort(result, 0, n-1);
    }
    
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    
    char* algo_name = (algorithm == 1) ? "Bubble Sort" : "Merge Sort";
    printf("%s took %.6f seconds\n", algo_name, time_spent);
    
    if (is_sorted(result, n)) {
        printf("✓ Array sorted correctly\n");
    } else {
        printf("✗ Sorting error!\n");
    }
}

void run_program2(void) {
    int arr[MAX_SIZE];
    int n = 0;
    int c; // для очистки буфера
    
    while (1) {
        print_menu();
        int choice;
        scanf("%d", &choice);
        
        // Очистка буфера
        while ((c = getchar()) != '\n' && c != EOF);
        
        if (choice == 5) {
            printf("Goodbye!\n");
            break;
        }
        
        if (choice == 4) {
            printf("Enter array size: ");
            scanf("%d", &n);
            while ((c = getchar()) != '\n' && c != EOF);
            
            if (n <= 0 || n > MAX_SIZE) {
                printf("Invalid size! Must be between 1 and %d\n", MAX_SIZE);
                continue;
            }
            generate_random_array(arr, n);
            write_to_file(arr, n, "data/input.txt");
            printf("Generated %d random numbers in data/input.txt\n", n);
            continue;
        }
        
        if (choice == 1 || choice == 2 || choice == 3) {
            printf("\nData source:\n");
            printf("1. Keyboard input\n");
            printf("2. Random generation\n");
            printf("3. Read from file\n");
            printf("Choice: ");
            int data_choice;
            scanf("%d", &data_choice);
            while ((c = getchar()) != '\n' && c != EOF);
            
            if (data_choice == 1) {
                printf("Enter array size: ");
                scanf("%d", &n);
                while ((c = getchar()) != '\n' && c != EOF);
                
                if (n <= 0 || n > MAX_SIZE) {
                    printf("Invalid size! Must be between 1 and %d\n", MAX_SIZE);
                    continue;
                }
                printf("Enter %d elements: ", n);
                for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
                while ((c = getchar()) != '\n' && c != EOF);
            } 
            else if (data_choice == 2) {
                printf("Enter array size: ");
                scanf("%d", &n);
                while ((c = getchar()) != '\n' && c != EOF);
                
                if (n <= 0 || n > MAX_SIZE) {
                    printf("Invalid size! Must be between 1 and %d\n", MAX_SIZE);
                    continue;
                }
                generate_random_array(arr, n);
                printf("Generated %d random numbers\n", n);
            } 
            else if (data_choice == 3) {
                n = read_from_file(arr, "data/input.txt");
                if (n == 0) continue;
            }
            else {
                printf("Invalid choice!\n");
                continue;
            }
            
            printf("\nOriginal array: ");
            print_array(arr, n);
            
            if (choice == 1) {
                printf("\n=== Bubble Sort ===\n");
                int bubble_result[MAX_SIZE];
                benchmark_sort(arr, n, 1, bubble_result);
                printf("Sorted array: ");
                print_array(bubble_result, n);
            } 
            else if (choice == 2) {
                printf("\n=== Merge Sort ===\n");
                int merge_result[MAX_SIZE];
                benchmark_sort(arr, n, 2, merge_result);
                printf("Sorted array: ");
                print_array(merge_result, n);
            } 
            else if (choice == 3) {
                printf("\n=== Benchmark Results ===\n");
                
                int bubble_result[MAX_SIZE];
                int merge_result[MAX_SIZE];
                
                printf("\n--- Bubble Sort ---\n");
                benchmark_sort(arr, n, 1, bubble_result);
                printf("Result: ");
                print_array(bubble_result, n);
                
                printf("\n--- Merge Sort ---\n");
                benchmark_sort(arr, n, 2, merge_result);
                printf("Result: ");
                print_array(merge_result, n);
                
                int same = 1;
                for (int i = 0; i < n; i++) {
                    if (bubble_result[i] != merge_result[i]) {
                        same = 0;
                        break;
                    }
                }
                printf("\n=== Comparison ===\n");
                if (same) {
                    printf("✓ Both algorithms produced identical results\n");
                } else {
                    printf("✗ Algorithms produced different results!\n");
                }
            }
        }
    }
}