#include "BaseEntity.h"

namespace FinanceApp {
    int BaseEntity::totalRecords = 0;

    BaseEntity::BaseEntity() : id(0), amount(0.0), category("Unknown") {
        totalRecords++;
    }

    BaseEntity::BaseEntity(int id, double amount, std::string category)
        : id(id), amount(amount), category(category) {
        totalRecords++;
    }

    BaseEntity::~BaseEntity() {
        totalRecords--;
    }

    BaseEntity::BaseEntity(const BaseEntity& other) {
        id = other.id;
        amount = other.amount;
        category = other.category;
        totalRecords++;
    }

    int BaseEntity::getTotalRecords() {
        return totalRecords;
    }

    BaseEntity& BaseEntity::operator=(const BaseEntity& other) {
        if (this != &other) {
            id = other.id;
            amount = other.amount;
            category = other.category;
        }
        return *this;
    }

    bool BaseEntity::operator==(const BaseEntity& other) const {
        return this->id == other.id;
    }
}