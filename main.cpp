#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <stdexcept> // для std::runtime_error

// ==========================================
// ЗАДАНИЕ 3: ЦЕПОЧКА ОТВЕТСТВЕННОСТИ (обновленное)
// ==========================================

// 1. Типы сообщений
enum class Type {
    Warning,
    Error,
    FatalError,
    Unknown
};

// 2. Класс сообщения
class LogMessage {
private:
    Type type_;
    std::string message_;
public:
    LogMessage(Type type, const std::string& message) : type_(type), message_(message) {}
    Type type() const { return type_; }
    const std::string& message() const { return message_; }
};

// 3. Базовый обработчик
class LogHandler {
protected:
    LogHandler* next_handler_ = nullptr;
public:
    virtual ~LogHandler() = default;

    LogHandler* set_next(LogHandler* handler) {
        next_handler_ = handler;
        return handler;
    }

    virtual void handle(const LogMessage& msg) {
        if (next_handler_) {
            next_handler_->handle(msg);
        }
    }
};

// 4. Конкретные обработчики
class FatalErrorHandler : public LogHandler {
public:
    void handle(const LogMessage& msg) override {
        if (msg.type() == Type::FatalError) {
            // По заданию: выбросить исключение
            throw std::runtime_error("Fatal Error: " + msg.message());
        }
        else {
            LogHandler::handle(msg); // Передаем дальше
        }
    }
};

class ErrorHandler : public LogHandler {
private:
    std::string file_path_;
public:
    explicit ErrorHandler(const std::string& file_path) : file_path_(file_path) {}

    void handle(const LogMessage& msg) override {
        if (msg.type() == Type::Error) {
            // По заданию: записать в файл
            std::ofstream file(file_path_, std::ios::app);
            if (file.is_open()) {
                file << "[ERROR] " << msg.message() << std::endl;
            }
        }
        else {
            LogHandler::handle(msg);
        }
    }
};

class WarningHandler : public LogHandler {
public:
    void handle(const LogMessage& msg) override {
        if (msg.type() == Type::Warning) {
            // По заданию: напечатать в консоль
            std::cout << "[WARNING] " << msg.message() << std::endl;
        }
        else {
            LogHandler::handle(msg);
        }
    }
};

class UnknownHandler : public LogHandler {
public:
    void handle(const LogMessage& msg) override {
        if (msg.type() == Type::Unknown) {
            // По заданию: выбросить исключение
            throw std::runtime_error("Unhandled message: " + msg.message());
        }
        else {
            LogHandler::handle(msg);
        }
    }
};

// ==========================================
// ПРОВЕРКА
// ==========================================
int main() {
    // Создаем обработчики
    FatalErrorHandler fatal_handler;
    ErrorHandler error_handler("log_errors.txt");
    WarningHandler warning_handler;
    UnknownHandler unknown_handler;

    // Строим цепочку: Fatal -> Error -> Warning -> Unknown
    fatal_handler.set_next(&error_handler)
        ->set_next(&warning_handler)
        ->set_next(&unknown_handler);

    // Создаем сообщения
    LogMessage msg1(Type::FatalError, "Критический сбой!");
    LogMessage msg2(Type::Error, "Ошибка сохранения.");
    LogMessage msg3(Type::Warning, "Мало места.");
    LogMessage msg4(Type::Unknown, "Что-то странное...");

    std::cout << "--- Отправка Warning ---" << std::endl;
    try {
        fatal_handler.handle(msg3);
    }
    catch (const std::exception& e) {
        std::cerr << "Poimano iskluchenie: " << e.what() << std::endl;
    }

    std::cout << "\n--- Отправка Error ---" << std::endl;
    try {
        fatal_handler.handle(msg2);
        std::cout << "Ошибка записана в файл log_errors.txt" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Poimano iskluchenie: " << e.what() << std::endl;
    }
    std::cout << "\n--- Отправка FatalError ---" << std::endl;
    try {
        fatal_handler.handle(msg1);
    }
    catch (const std::exception& e) {
        std::cerr << "Poimano iskluchenie: " << e.what() << std::endl;
    }

    std::cout << "\n--- Otpravka Unknown ---" << std::endl;
    try {
        fatal_handler.handle(msg4);
    }
    catch (const std::exception& e) {
        std::cerr << "Poimano iskluchenie: " << e.what() << std::endl;
    }

    return 0;
}