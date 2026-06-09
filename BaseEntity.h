#ifndef BASEENTITY_H
#define BASEENTITY_H

#include <string>
#include <iostream>

namespace FinanceApp {
    class BaseEntity {
    protected:
        int id;
        double amount;
        std::string category;
        static int totalRecords;

    public:
        BaseEntity();
        BaseEntity(int id, double amount, std::string category);
        virtual ~BaseEntity();

        BaseEntity(const BaseEntity& other);

        int getId() const { return id; }
        double getAmount() const { return amount; }
        std::string getCategory() const { return category; }

        void setAmount(double amt) { this->amount = amt; }
        void setCategory(std::string cat) { this->category = cat; }

        static int getTotalRecords();

        virtual void display() const = 0;
        virtual std::string getType() const = 0;
        virtual void save(std::ostream& os) const = 0;
        virtual void load(std::istream& is) = 0;

        BaseEntity& operator=(const BaseEntity& other);
        bool operator==(const BaseEntity& other) const;
    };
}

#endif