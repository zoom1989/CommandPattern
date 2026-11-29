#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>

// ==========================================
// 1. Интерфейс Наблюдателя (Observer)
// ==========================================
class Observer {
public:
    virtual ~Observer() = default;
    virtual void onWarning(const std::string& message) {}
    virtual void onError(const std::string& message) {}
    virtual void onFatalError(const std::string& message) {}
};

// ==========================================
// 2. Иерархия классов-наблюдателей
// ==========================================

// Класс для предупреждений (только консоль)
class WarningObserver : public Observer {
public:
    void onWarning(const std::string& message) override {
        std::cout << "[WARNING] " << message << std::endl;
    }
};

// Класс для ошибок (только файл)
class ErrorObserver : public Observer {
private:
    std::string file_path_;
public:
    explicit ErrorObserver(const std::string& file_path) : file_path_(file_path) {}

    void onError(const std::string& message) override {
        std::ofstream file(file_path_, std::ios::app);
        if (file.is_open()) {
            file << "[ERROR] " << message << std::endl;
        }
    }
};

// Класс для фатальных ошибок (и консоль, и файл)
class FatalErrorObserver : public Observer {
private:
    std::string file_path_;
public:
    explicit FatalErrorObserver(const std::string& file_path) : file_path_(file_path) {}

    void onFatalError(const std::string& message) override {
        // 1. Вывод в консоль
        std::cout << "[FATAL] " << message << std::endl;

        // 2. Вывод в файл
        std::ofstream file(file_path_, std::ios::app);
        if (file.is_open()) {
            file << "[FATAL] " << message << std::endl;
        }
    }
};

// ==========================================
// 3. Наблюдаемый класс (Subject)
// ==========================================
class Observable {
private:
    std::vector<Observer*> observers_; // Не владеющие указатели

public:
    // Добавление наблюдателя
    void addObserver(Observer* observer) {
        if (observer) {
            observers_.push_back(observer);
        }
    }

    // Удаление наблюдателя (критически важно для корректного разрушения!)
    void removeObserver(Observer* observer) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), observer),
            observers_.end()
        );
    }

    // Уведомления
    void warning(const std::string& message) const {
        for (auto* obs : observers_) {
            obs->onWarning(message);
        }
    }

    void error(const std::string& message) const {
        for (auto* obs : observers_) {
            obs->onError(message);
        }
    }

    void fatalError(const std::string& message) const {
        for (auto* obs : observers_) {
            obs->onFatalError(message);
        }
    }
};

// ==========================================
// Проверка работы
// ==========================================
int main() {
    Observable subject;

    WarningObserver warn_obs;
    ErrorObserver error_obs("errors.txt");
    FatalErrorObserver fatal_obs("fatals.txt");

    // Подписываем наблюдателей
    subject.addObserver(&warn_obs);
    subject.addObserver(&error_obs);
    subject.addObserver(&fatal_obs);

    std::cout << "--- Отправляем события ---" << std::endl;
    subject.warning("Это предупреждение (только консоль)");
    subject.error("Это ошибка (только файл)");
    subject.fatalError("Это фатальная ошибка (консоль + файл)");

    std::cout << "\n--- Отписываем наблюдателя за ошибками ---" << std::endl;
    subject.removeObserver(&error_obs);

    std::cout << "Proverte Faily 'errors.txt' и 'fatals.txt' в папке проекта." << std::endl;

    return 0;
}