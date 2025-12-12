#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <ctype.h>

#define COLOR_UNSIGNED "\033[1;35m"
#define COLOR_RESET "\033[0m"

void set_color(const char *color) { 
    printf("%s", color);
}

void reset_color(void) {
    printf("%s", COLOR_RESET);
}

int program1_main(int argc, char *argv[]) { 
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename.c>\n", argv[0]); 
        return 1;
    }

    FILE *file = fopen(argv[1], "r"); 
    if (!file) {
        perror("Error opening file"); 
        return 1;
    }

    char line[1024];
    int in_comment = 0; 
    int in_string = 0;

    while (fgets(line, sizeof(line), file)) { 
        for (int i = 0; line[i] != '\0'; i++) {
            if (!in_string && !in_comment && line[i] == '/' && line[i+1] == '*') { 
                in_comment = 1;
                putchar(line[i]); 
                putchar(line[i+1]); 
                i++;
                continue;
            }
            if (in_comment && line[i] == '*' && line[i+1] == '/') { 
                in_comment = 0;
                putchar(line[i]); 
                putchar(line[i+1]); 
                i++;
                continue;
            }

            if (!in_string && !in_comment && line[i] == '/' && line[i+1] == '/') { 
                in_comment = 1;
            }

            if (!in_comment && line[i] == '\"') { 
                in_string = !in_string;
            }

            if (in_comment || in_string) { 
                putchar(line[i]);
                continue;
            }

            if (strncmp(&line[i], "unsigned", 8) == 0 &&
                (line[i+8] == ' ' || line[i+8] == '\t' || line[i+8] == '\n' || 
                 line[i+8] == '*' || line[i+8] == ';' || line[i+8] == ',')) {

                set_color(COLOR_UNSIGNED); 
                printf("unsigned");
                reset_color(); 
                i += 7;

                while (line[i+1] == ' ' || line[i+1] == '\t') { 
                    putchar(line[i+1]);
                    i++;
                }

                int j = i + 1;
                while (line[j] == ' ' || line[j] == '\t') j++;

                if (isalpha(line[j]) || line[j] == '_') {  
                    set_color(COLOR_UNSIGNED);   
                    while (isalnum(line[j]) || line[j] == '_') {
                        putchar(line[j]); 
                        j++;
                    }
                    reset_color(); 
                    i = j - 1;
                }
            } else {
                putchar(line[i]);
            }
        }
        in_comment = 0;
    }

    fclose(file); 
    return 0;
}

void run_program1(void) {
    char filename[256];
    printf("Введите имя C-файла для анализа: ");
    scanf("%255s", filename);
    
    // Очистка буфера встроенная
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    char* argv[] = {"1", filename, NULL};
    program1_main(2, argv);
}