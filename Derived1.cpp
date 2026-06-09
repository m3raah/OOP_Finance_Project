#include "Derived1.h"

namespace FinanceApp {
    Income::Income() : BaseEntity(), source("Unknown") {}

    Income::Income(int id, double amount, std::string category, std::string source)
        : BaseEntity(id, amount, category), source(source) {
    }

    void Income::display() const {
        std::cout << "[Доход] ID: " << id << " | Сумма: " << amount
            << " | Категория: " << category << " | Источник: " << source << "\n";
    }

    void Income::save(std::ostream& os) const {
        os << "INCOME\n" << id << "\n" << amount << "\n" << category << "\n" << source << "\n";
    }

    void Income::load(std::istream& is) {
        is >> id >> amount;
        is.ignore();
        std::getline(is, category);
        std::getline(is, source);
    }
}