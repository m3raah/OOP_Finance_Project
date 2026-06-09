#include <iostream>
#include <memory>
#include <clocale>
#include "Repository.h"
#include "Exception.h"

using namespace FinanceApp;

void printMenu() {
    std::cout << "\n=== МЕНЕДЖЕР ЛИЧНЫХ ФИНАНСОВ ===\n"
        << "1. Добавить доход\n"
        << "2. Добавить расход\n"
        << "3. Просмотреть всё\n"
        << "4. Редактировать по индексу\n"
        << "5. Удалить по ID\n"
        << "6. Поиск по категории\n"
        << "7. Сортировать по сумме\n"
        << "8. Отменить последнее удаление (Undo)\n"
        << "9. Сохранить и выйти\n"
        << "Всего объектов в памяти: " << BaseEntity::getTotalRecords() << "\n"
        << "Выберите пункт: ";
}

int main() {
    system("chcp 65001 > nul");

    Repository repo;
    const std::string filename = "data.txt";

    // Автоматическая загрузка при старте
    repo.loadFromFile(filename);

    int choice;
    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cout << "Неверный ввод! Выход.\n";
            break;
        }

        try {
            if (choice == 1) {
                int id; double amt; std::string cat, src;
                std::cout << "Введите ID, Сумму, Категорию, Источник через пробел:\n";
                std::cin >> id >> amt >> cat >> src;
                repo.add(std::make_unique<Income>(id, amt, cat, src));
            }
            else if (choice == 2) {
                int id; double amt; std::string cat; bool mand;
                std::cout << "Введите ID, Сумму, Категорию, Обязательный(1-да, 0-нет) через пробел:\n";
                std::cin >> id >> amt >> cat >> mand;
                repo.add(std::make_unique<Expense>(id, amt, cat, mand));
            }
            else if (choice == 3) {
                repo.displayAll();
            }
            else if (choice == 4) {
                if (repo.size() == 0) {
                    std::cout << "Список пуст!\n";
                    continue;
                }
                size_t index;
                std::cout << "Введите индекс (от 0 до " << repo.size() - 1 << "): ";
                std::cin >> index;
                BaseEntity* entity = repo[index];
                double newAmt;
                std::cout << "Текущая сумма: " << entity->getAmount() << ". Введите новую сумму: ";
                std::cin >> newAmt;
                entity->setAmount(newAmt);
                std::cout << "Успешно изменено!\n";
            }
            else if (choice == 5) {
                int id;
                std::cout << "Введите ID для удаления: ";
                std::cin >> id;
                repo.removeById(id);
            }
            else if (choice == 6) {
                std::string cat;
                std::cout << "Введите категорию для поиска: ";
                std::cin >> cat;
                repo.searchByCategory(cat);
            }
            else if (choice == 7) {
                repo.sortByAmount();
            }
            else if (choice == 8) {
                repo.undoDelete();
            }
            else if (choice == 9) {
                repo.saveToFile(filename);
                std::cout << "Данные сохранены. Выход из программы.\n";
                break;
            }
            else {
                std::cout << "Неверный пункт меню.\n";
            }
        }
        catch (const FinanceException& ex) {
            std::cerr << "[ОШИБКА]: " << ex.what() << "\n";
        }
        catch (const std::exception& ex) {
            std::cerr << "[СИСТЕМНАЯ ОШИБКА]: " << ex.what() << "\n";
        }
    }
    return 0;
}