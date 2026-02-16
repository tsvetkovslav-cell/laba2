#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <sstream>
#include <cctype>
#define NOMINMAX
#include <windows.h>

// Перечисление для категорий вкладов (требование 3)
enum class DepositCategory {
    SHORT_TERM,   // Краткосрочный
    LONG_TERM,    // Долгосрочный
    SPECIAL,      // Специальный
    SAVINGS       // Накопительный
};

class DepositType {
public:
    std::string name;
    double interestRate;
    DepositCategory category;  // Новое поле - категория вклада

    DepositType(const std::string& n, double rate, DepositCategory cat)
        : name(n), interestRate(rate), category(cat) {
    }

    // Метод для получения строкового представления категории
    std::string getCategoryString() const {
        switch (category) {
        case DepositCategory::SHORT_TERM: return "Краткосрочный";
        case DepositCategory::LONG_TERM: return "Долгосрочный";
        case DepositCategory::SPECIAL: return "Специальный";
        case DepositCategory::SAVINGS: return "Накопительный";
        default: return "Неизвестно";
        }
    }
};

class Client {
public:
    std::string firstName;
    double depositAmount;
    DepositType* depositType;

    Client(const std::string& first)
        : firstName(first), depositAmount(0), depositType(nullptr) {
    }

    ~Client() {
        // Деструктор не удаляет depositType, так как он управляется Bank
    }
};

class Bank {
private:
    static Bank* instance;
    std::vector<DepositType*> depositTypes;
    std::vector<Client*> clients;

    Bank() {}

public:
    static Bank* getInstance() {
        if (instance == nullptr) {
            instance = new Bank();
        }
        return instance;
    }

    ~Bank() {
        for (auto type : depositTypes) delete type;
        for (auto client : clients) delete client;
    }

    void addDepositType(const std::string& name, double rate, DepositCategory category) {
        depositTypes.push_back(new DepositType(name, rate, category));
    }

    void addClient(const std::string& first) {
        clients.push_back(new Client(first));
    }

    Client* findClient(const std::string& name) {
        for (auto client : clients) {
            if (client->firstName == name) {
                return client;
            }
        }
        return nullptr;
    }

    DepositType* findDepositType(const std::string& name) {
        for (auto type : depositTypes) {
            if (type->name == name) {
                return type;
            }
        }
        return nullptr;
    }

    bool makeDeposit(const std::string& clientName, const std::string& depositName, double amount) {
        Client* client = findClient(clientName);
        DepositType* type = findDepositType(depositName);

        if (client && type && amount > 0) {
            client->depositAmount = amount;
            client->depositType = type;
            return true;
        }
        return false;
    }

    double calculateClientInterest(const std::string& clientName) {
        Client* client = findClient(clientName);
        if (client && client->depositType && client->depositAmount > 0) {
            return client->depositAmount * client->depositType->interestRate / 100.0;
        }
        return 0.0;
    }

    double calculateTotalInterest() {
        double total = 0.0;
        for (auto client : clients) {
            if (client->depositType && client->depositAmount > 0) {
                total += client->depositAmount * client->depositType->interestRate / 100.0;
            }
        }
        return total;
    }

    Client* findTopPayer() {
        Client* topClient = nullptr;
        double maxInterest = 0.0;

        for (auto client : clients) {
            if (client->depositType && client->depositAmount > 0) {
                double interest = client->depositAmount * client->depositType->interestRate / 100.0;
                if (interest > maxInterest) {
                    maxInterest = interest;
                    topClient = client;
                }
            }
        }
        return topClient;
    }

    // Новый метод: получение вкладов по категории
    std::vector<DepositType*> getDepositsByCategory(DepositCategory category) {
        std::vector<DepositType*> result;
        for (auto type : depositTypes) {
            if (type->category == category) {
                result.push_back(type);
            }
        }
        return result;
    }

    const std::vector<DepositType*>& getDepositTypes() const { return depositTypes; }
    const std::vector<Client*>& getClients() const { return clients; }
};

Bank* Bank::instance = nullptr;

bool isStringValidDouble(const std::string& str) {
    if (str.empty()) return false;

    std::istringstream iss(str);
    double d;
    iss >> d;

    return !iss.fail() && iss.eof();
}

bool isStringValidInt(const std::string& str) {
    if (str.empty()) return false;

    std::istringstream iss(str);
    int i;
    iss >> i;

    return !iss.fail() && iss.eof();
}

double getValidatedDouble(const std::string& prompt, double minValue = 0.0, double maxValue = std::numeric_limits<double>::max()) {
    std::string input;
    double value;

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);

        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        if (input.empty()) {
            std::cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова: ";
            continue;
        }

        bool isValid = true;
        bool hasDecimalPoint = false;
        bool hasDigit = false;

        for (size_t i = 0; i < input.length(); ++i) {
            char c = input[i];

            if (i == 0 && (c == '-' || c == '+')) {
                continue;
            }
            else if (std::isdigit(static_cast<unsigned char>(c))) {
                hasDigit = true;
            }
            else if (c == '.' && !hasDecimalPoint) {
                hasDecimalPoint = true;
            }
            else {
                isValid = false;
                break;
            }
        }

        if (!isValid || !hasDigit) {
            std::cout << "Ошибка! Введите число (например: 5, 10.5, 7.25): ";
            continue;
        }

        std::istringstream iss(input);
        if (!(iss >> value)) {
            std::cout << "Ошибка! Не удалось преобразовать в число. Попробуйте снова: ";
            continue;
        }

        char remaining;
        if (iss >> remaining) {
            std::cout << "Ошибка! Ввод содержит недопустимые символы. Попробуйте снова: ";
            continue;
        }

        if (value < minValue) {
            std::cout << "Ошибка! Число должно быть не меньше " << minValue << ". Попробуйте снова: ";
            continue;
        }

        if (value > maxValue) {
            std::cout << "Ошибка! Число слишком большое. Максимальное значение: " << maxValue << ". Попробуйте снова: ";
            continue;
        }

        return value;
    }
}

std::string getValidatedString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);

        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        if (value.empty()) {
            std::cout << "Ошибка! Поле не может быть пустым: ";
        }
        else {
            return value;
        }
    }
}

// Функция для выбора категории вклада
DepositCategory getDepositCategoryChoice() {
    std::cout << "\nВыберите категорию вклада:\n";
    std::cout << "1. Краткосрочный\n";
    std::cout << "2. Долгосрочный\n";
    std::cout << "3. Специальный\n";
    std::cout << "4. Накопительный\n";

    while (true) {
        int choice = static_cast<int>(getValidatedDouble("Ваш выбор (1-4): ", 1, 4));

        switch (choice) {
        case 1: return DepositCategory::SHORT_TERM;
        case 2: return DepositCategory::LONG_TERM;
        case 3: return DepositCategory::SPECIAL;
        case 4: return DepositCategory::SAVINGS;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }
}

Client* getValidatedClientName(Bank* bank, const std::string& prompt, bool mustExist = true) {
    std::string name;
    while (true) {
        name = getValidatedString(prompt);

        Client* client = bank->findClient(name);
        bool clientExists = (client != nullptr);

        if (mustExist && !clientExists) {
            std::cout << "Ошибка! Клиент с именем '" << name << "' не найден.\n";

            auto clients = bank->getClients();
            if (!clients.empty()) {
                std::cout << "Доступные клиенты:\n";
                for (auto c : clients) {
                    std::cout << "  - " << c->firstName << "\n";
                }
            }

            std::cout << "Попробуйте снова.\n";
        }
        else if (!mustExist && clientExists) {
            std::cout << "Ошибка! Клиент с именем '" << name << "' уже существует.\n";
            std::cout << "Пожалуйста, введите другое имя: ";
        }
        else {
            return client;  // Возвращаем указатель на клиента
        }
    }
}

std::string getValidatedDepositName(Bank* bank, const std::string& prompt, bool mustExist = true) {
    std::string name;
    while (true) {
        name = getValidatedString(prompt);

        bool depositExists = (bank->findDepositType(name) != nullptr);

        if (mustExist && !depositExists) {
            std::cout << "Ошибка! Вклад с названием '" << name << "' не найден.\n";

            auto depositTypes = bank->getDepositTypes();
            if (!depositTypes.empty()) {
                std::cout << "Доступные типы вкладов:\n";
                for (auto type : depositTypes) {
                    std::cout << "  - " << type->name << " (ставка: " << type->interestRate
                        << "%, категория: " << type->getCategoryString() << ")\n";
                }
            }

            std::cout << "Попробуйте снова.\n";
        }
        else if (!mustExist && depositExists) {
            std::cout << "Ошибка! Вклад с названием '" << name << "' уже существует.\n";
            std::cout << "Пожалуйста, введите другое название: ";
        }
        else {
            return name;
        }
    }
}

int getValidatedMenuChoice() {
    std::string input;
    int choice;

    while (true) {
        std::cout << "Выберите действие: ";
        std::getline(std::cin, input);

        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        bool isValid = true;
        for (char c : input) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                isValid = false;
                break;
            }
        }

        if (!isValid) {
            std::cout << "Неверный ввод! Введите число от 1 до 11: ";
            continue;
        }

        std::istringstream iss(input);
        if (!(iss >> choice)) {
            std::cout << "Неверный ввод! Введите число от 1 до 11: ";
            continue;
        }

        if (choice >= 1 && choice <= 11) {
            return choice;
        }
        else {
            std::cout << "Неверный выбор! Введите число от 1 до 11: ";
        }
    }
}

void showMenu() {
    std::cout << "\n=== Банковская система ===\n";
    std::cout << "1. Добавить тип вклада\n";
    std::cout << "2. Зарегистрировать клиента\n";
    std::cout << "3. Открыть вклад\n";
    std::cout << "4. Рассчитать проценты по вкладу клиента\n";
    std::cout << "5. Рассчитать общую сумму выплат по процентам\n";
    std::cout << "6. Найти клиента с максимальными процентами\n";
    std::cout << "7. Показать все типы вкладов\n";
    std::cout << "8. Показать всех клиентов\n";
    std::cout << "9. Показать все вклады\n";
    std::cout << "10. Показать вклады по категории\n";
    std::cout << "11. Выход\n";
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Bank* bank = Bank::getInstance();
    int choice;

    do {
        showMenu();
        choice = getValidatedMenuChoice();

        switch (choice) {
        case 1: {
            std::string name = getValidatedDepositName(bank, "Введите название вклада: ", false);
            double rate = getValidatedDouble("Введите процентную ставку: ", 0.0, 1000.0);
            DepositCategory category = getDepositCategoryChoice();

            bank->addDepositType(name, rate, category);
            std::cout << "Тип вклада '" << name << "' ("
                << DepositType("", 0, category).getCategoryString()
                << ") добавлен успешно!\n";
            break;
        }

        case 2: {
            std::string firstName = getValidatedString("Введите имя клиента: ");

            // Проверка на уникальность имени
            if (bank->findClient(firstName) != nullptr) {
                std::cout << "Ошибка! Клиент с таким именем уже существует.\n";
                break;
            }

            bank->addClient(firstName);
            std::cout << "Клиент зарегистрирован успешно!\n";
            break;
        }

        case 3: {
            if (bank->getClients().empty()) {
                std::cout << "Нет зарегистрированных клиентов. Сначала зарегистрируйте клиента.\n";
                break;
            }

            if (bank->getDepositTypes().empty()) {
                std::cout << "Нет типов вкладов. Сначала добавьте тип вклада.\n";
                break;
            }

            std::cout << "\nСписок клиентов:\n";
            for (auto client : bank->getClients()) {
                std::cout << "Имя: " << client->firstName;
                if (client->depositType) {
                    std::cout << " (Уже есть вклад: " << client->depositType->name << ")";
                }
                std::cout << "\n";
            }

            std::string clientName = getValidatedString("\nВведите имя клиента: ");
            Client* client = bank->findClient(clientName);

            if (!client) {
                std::cout << "Клиент не найден.\n";
                break;
            }

            std::cout << "\nДоступные типы вкладов:\n";
            for (auto type : bank->getDepositTypes()) {
                std::cout << "Вклад: " << type->name
                    << ", Ставка: " << type->interestRate << "%"
                    << ", Категория: " << type->getCategoryString() << "\n";
            }

            std::string depositName = getValidatedDepositName(bank, "\nВведите название вклада: ");
            double amount = getValidatedDouble("Введите сумму вклада: ", 0.0);

            if (amount > 1000000000) {
                std::cout << "Ошибка! Сумма слишком большая. Максимальная сумма: 1,000,000,000\n";
                break;
            }

            if (bank->makeDeposit(clientName, depositName, amount)) {
                std::cout << "Вклад открыт успешно!\n";
            }
            else {
                std::cout << "Ошибка! Не удалось открыть вклад.\n";
            }
            break;
        }

        case 4: {
            if (bank->getClients().empty()) {
                std::cout << "Нет зарегистрированных клиентов.\n";
                break;
            }

            std::cout << "\nСписок клиентов:\n";
            for (auto client : bank->getClients()) {
                std::cout << "Имя: " << client->firstName;
                if (client->depositType) {
                    std::cout << " (Вклад: " << client->depositType->name << ")";
                }
                std::cout << "\n";
            }

            std::string clientName = getValidatedString("\nВведите имя клиента: ");

            double interest = bank->calculateClientInterest(clientName);
            if (interest > 0) {
                std::cout << "Сумма процентов по вкладу: " << std::fixed << std::setprecision(2) << interest << "\n";
            }
            else {
                std::cout << "У клиента '" << clientName << "' нет открытого вклада.\n";
            }
            break;
        }

        case 5: {
            if (bank->getClients().empty()) {
                std::cout << "Нет зарегистрированных клиентов.\n";
                break;
            }

            double totalInterest = bank->calculateTotalInterest();
            if (totalInterest > 0) {
                std::cout << "Общая сумма выплат по процентам: " << std::fixed << std::setprecision(2) << totalInterest << "\n";
            }
            else {
                std::cout << "Нет открытых вкладов для расчета процентов.\n";
            }
            break;
        }

        case 6: {
            Client* topClient = bank->findTopPayer();
            if (topClient) {
                double interest = bank->calculateClientInterest(topClient->firstName);
                std::cout << "Клиент с максимальными процентами: " << topClient->firstName << "\n";
                std::cout << "Вклад: " << topClient->depositType->name << "\n";
                std::cout << "Сумма процентов: " << std::fixed << std::setprecision(2) << interest << "\n";
            }
            else {
                std::cout << "Нет клиентов с открытыми вкладами.\n";
            }
            break;
        }

        case 7: {
            std::cout << "\n=== Типы вкладов ===\n";
            auto depositTypes = bank->getDepositTypes();
            if (depositTypes.empty()) {
                std::cout << "Нет добавленных типов вкладов.\n";
            }
            else {
                for (auto type : depositTypes) {
                    std::cout << "Вклад: " << type->name
                        << ", Ставка: " << type->interestRate << "%"
                        << ", Категория: " << type->getCategoryString() << "\n";
                }
            }
            break;
        }

        case 8: {
            std::cout << "\n=== Клиенты ===\n";
            auto clients = bank->getClients();
            if (clients.empty()) {
                std::cout << "Нет зарегистрированных клиентов.\n";
            }
            else {
                for (auto client : clients) {
                    std::cout << "Имя: " << client->firstName;
                    if (client->depositType) {
                        std::cout << " (Вклад: " << client->depositType->name
                            << ", Сумма: " << std::fixed << std::setprecision(2)
                            << client->depositAmount << ")";
                    }
                    std::cout << "\n";
                }
            }
            break;
        }

        case 9: {
            std::cout << "\n=== Открытые вклады ===\n";
            bool hasDeposits = false;
            for (auto client : bank->getClients()) {
                if (client->depositType && client->depositAmount > 0) {
                    hasDeposits = true;
                    double interest = client->depositAmount * client->depositType->interestRate / 100.0;
                    std::cout << "Клиент: " << client->firstName;
                    std::cout << ", Вклад: " << client->depositType->name;
                    std::cout << " (" << client->depositType->getCategoryString() << ")";
                    std::cout << ", Сумма: " << std::fixed << std::setprecision(2) << client->depositAmount;
                    std::cout << ", Проценты: " << interest << "\n";
                }
            }
            if (!hasDeposits) {
                std::cout << "Нет открытых вкладов.\n";
            }
            break;
        }

        case 10: {
            std::cout << "\n=== Вклады по категории ===\n";
            DepositCategory category = getDepositCategoryChoice();
            auto deposits = bank->getDepositsByCategory(category);

            if (deposits.empty()) {
                std::cout << "Нет вкладов в выбранной категории.\n";
            }
            else {
                std::cout << "Вклады в категории '"
                    << DepositType("", 0, category).getCategoryString() << "':\n";
                for (auto type : deposits) {
                    std::cout << "  - " << type->name
                        << " (ставка: " << type->interestRate << "%)\n";
                }
            }
            break;
        }

        case 11:
            std::cout << "Выход из программы...\n";
            break;
        }

    } while (choice != 11);

    delete bank;
    return 0;
}