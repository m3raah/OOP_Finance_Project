#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <exception>
#include <string>

namespace FinanceApp {
    class FinanceException : public std::exception {
    private:
        std::string message;
    public:
        explicit FinanceException(std::string msg) : message(std::move(msg)) {}
        const char* what() const noexcept override { return message.c_str(); }
    };
}

#endif