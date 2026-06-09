#include "Derived2.h"

namespace FinanceApp {
    Expense::Expense() : BaseEntity(), isMandatory(false) {}

    Expense::Expense(int id, double amount, std::string category, bool isMandatory)
        : BaseEntity(id, amount, category), isMandatory(isMandatory) {
    }

    void Expense::display() const {
        std::cout << "[Расход] ID: " << id << " | Сумма: " << amount
            << " | Категория: " << category
            << " | Обязательный: " << (isMandatory ? "Да" : "Нет") << "\n";
    }

    void Expense::save(std::ostream& os) const {
        os << "EXPENSE\n" << id << "\n" << amount << "\n" << category << "\n" << isMandatory << "\n";
    }

    void Expense::load(std::istream& is) {
        is >> id >> amount;
        is.ignore();
        std::getline(is, category);
        is >> isMandatory;
    }
}