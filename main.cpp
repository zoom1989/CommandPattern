#include <iostream>
#include <fstream>
#include <string>

// 1. Базовый класс Команды
class LogCommand {
public:
    virtual ~LogCommand() = default;
    virtual void print(const std::string& message) = 0;
};

// 2. Наследник для вывода в консоль
class ConsoleLogCommand : public LogCommand {
public:
    void print(const std::string& message) override {
        std::cout << message << std::endl;
    }
};

// 3. Наследник для вывода в файл
class FileLogCommand : public LogCommand {
private:
    std::string file_path_;
public:
    explicit FileLogCommand(const std::string& file_path) : file_path_(file_path) {}

    void print(const std::string& message) override {
        // Открываем файл в режиме добавления (append), чтобы не перезаписывать старые логи
        std::ofstream file(file_path_, std::ios::app);
        if (file.is_open()) {
            file << message << std::endl;
            file.close();
        }
        else {
            std::cerr << "Ошибка: не удалось открыть файл " << file_path_ << std::endl;
        }
    }
};

// 4. Функция, выполняющая команду (в задании опечатка "oid", должно быть "void")
void print(LogCommand& command, const std::string& message) {
    command.print(message);
}

// ==========================================
// Проверка работы
// ==========================================
int main() {
    std::cout << "--- Тест: Вывод в консоль ---" << std::endl;
    ConsoleLogCommand console_logger;
    print(console_logger, "Привет, это лог в консоль!");

    std::cout << "\n--- Тест: Вывод в файл ---" << std::endl;
    FileLogCommand file_logger("log.txt");
    print(file_logger, "Первая строка лога.");
    print(file_logger, "Вторая строка лога.");

    std::cout << "Проверь файл 'log.txt' в папке с проектом." << std::endl;

    return 0;
}