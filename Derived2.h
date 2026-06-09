#ifndef DERIVED2_H
#define DERIVED2_H

#include "BaseEntity.h"

namespace FinanceApp {
    class Expense : public BaseEntity {
    private:
        bool isMandatory;

    public:
        Expense();
        Expense(int id, double amount, std::string category, bool isMandatory);

        void display() const override;
        std::string getType() const override { return "EXPENSE"; }
        void save(std::ostream& os) const override;
        void load(std::istream& is) override;

        bool getIsMandatory() const { return isMandatory; }
        void setIsMandatory(bool val) { this->isMandatory = val; }
    };
}

#endif