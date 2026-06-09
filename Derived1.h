#ifndef DERIVED1_H
#define DERIVED1_H

#include "BaseEntity.h"

namespace FinanceApp {
    class Income : public BaseEntity {
    private:
        std::string source;

    public:
        Income();
        Income(int id, double amount, std::string category, std::string source);

        void display() const override;
        std::string getType() const override { return "INCOME"; }
        void save(std::ostream& os) const override;
        void load(std::istream& is) override;

        std::string getSource() const { return source; }
        void setSource(std::string src) { this->source = src; }
    };
}

#endif