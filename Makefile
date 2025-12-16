CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
SRC = src/1.c src/2.c src/3.c src/4.c src/5.c
OBJ = $(SRC:.c=.o)
TARGET = algorithms_menu

# Цвета для вывода
GREEN = \033[0;32m
RED = \033[0;31m
NC = \033[0m

all: $(TARGET)

$(TARGET): main.c $(OBJ)
	@echo "$(GREEN)Компиляция главного меню...$(NC)"
	$(CC) $(CFLAGS) main.c $(OBJ) -o $(TARGET)
	@echo "$(GREEN)Готово! Исполняемый файл: $(TARGET)$(NC)"

%.o: %.c
	@echo "$(GREEN)Компиляция $<...$(NC)"
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@echo "$(RED)Очистка скомпилированных файлов...$(NC)"
	rm -f $(OBJ) $(TARGET)
	@echo "$(GREEN)Очистка завершена$(NC)"

run: $(TARGET)
	@echo "$(GREEN)Запуск программы...$(NC)"
	./$(TARGET)

help:
	@echo "$(GREEN)Доступные команды:$(NC)"
	@echo "  make      - компиляция программы"
	@echo "  make run  - компиляция и запуск"
	@echo "  make clean - удаление скомпилированных файлов"
	@echo "  make help - вывод этой справки"

.PHONY: all clean run help