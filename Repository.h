#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <vector>
#include <memory>
#include <fstream>
#include <algorithm>
#include "BaseEntity.h"
#include "Derived1.h"
#include "Derived2.h"
#include "Stack.h"
#include "Exception.h"

namespace FinanceApp {
    class Repository {
    private:
        std::vector<std::unique_ptr<BaseEntity>> items;
        Stack<std::shared_ptr<BaseEntity>> deletedStack;

    public:
        BaseEntity* operator[](size_t index) {
            if (index >= items.size()) throw FinanceException("Индекс вне диапазона!");
            return items[index].get();
        }

        void add(std::unique_ptr<BaseEntity> item) {
            items.push_back(std::move(item));
        }

        void displayAll() const {
            if (items.empty()) {
                std::cout << "Список пуст.\n";
                return;
            }
            for (auto it = items.begin(); it != items.end(); ++it) {
                (*it)->display();
            }
        }

        void removeById(int id) {
            auto it = std::find_if(items.begin(), items.end(), [id](const auto& item) {
                return item->getId() == id;
                });

            if (it != items.end()) {
                std::shared_ptr<BaseEntity> shared(it->release());
                deletedStack.push(shared);
                items.erase(it);
                std::cout << "Объект удален. Восстановить можно через меню отмены.\n";
            }
            else {
                throw FinanceException("Объект с таким ID не найден!");
            }
        }

        void undoDelete() {
            if (deletedStack.isEmpty()) {
                throw FinanceException("Нет удаленных элементов для восстановления.");
            }
            auto shared = deletedStack.pop();
            if (shared->getType() == "INCOME") {
                auto raw = dynamic_cast<Income*>(shared.get());
                items.push_back(std::make_unique<Income>(*raw));
            }
            else {
                auto raw = dynamic_cast<Expense*>(shared.get());
                items.push_back(std::make_unique<Expense>(*raw));
            }
            std::cout << "Удаление отменено!\n";
        }

        void sortByAmount() {
            std::sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
                return a->getAmount() < b->getAmount();
                });
            std::cout << "Отсортировано по сумме.\n";
        }

        void searchByCategory(const std::string& cat) const {
            bool found = false;
            for (const auto& item : items) {
                if (item->getCategory() == cat) {
                    item->display();
                    found = true;
                }
            }
            if (!found) std::cout << "Ничего не найдено в категории: " << cat << "\n";
        }

        void saveToFile(const std::string& filename) const {
            std::ofstream out(filename);
            if (!out) throw FinanceException("Не удалось открыть файл для записи!");
            for (const auto& item : items) {
                item->save(out);
            }
        }

        void loadFromFile(const std::string& filename) {
            std::ifstream in(filename);
            if (!in) return;
            items.clear();
            std::string type;
            while (in >> type) {
                if (type == "INCOME") {
                    auto item = std::make_unique<Income>();
                    item->load(in);
                    items.push_back(std::move(item));
                }
                else if (type == "EXPENSE") {
                    auto item = std::make_unique<Expense>();
                    item->load(in);
                    items.push_back(std::move(item));
                }
            }
        }

        size_t size() const { return items.size(); }
    };
}

#endif