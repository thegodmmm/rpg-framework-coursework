//
// ФАЙЛ payment.cpp
//
#include "payment.hpp"

#include <sstream>

namespace rpg
{

namespace
{

// Собирает operator() нескольких лямбд в один функциональный объект:
// std::visit требует, чтобы обработчик умел вызываться для любого варианта.
template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

std::string FormatRubles(Rubles amount)
{
    std::ostringstream out;
    out << amount;
    return out.str();
}

} // namespace

std::string DescribePayment(const Payment& payment)
{
    return std::visit(Overloaded{
                         [](const Cash& cash) { return "наличными " + FormatRubles(cash.amount); },
                         [](const Card& card) {
                             return "картой *" + card.lastDigits + " " + FormatRubles(card.amount);
                         },
                         [](const Waiver& waiver) { return "списано: " + waiver.reason; },
                     },
                     payment);
}

Rubles PaidAmount(const Payment& payment)
{
    // Обобщённая лямбда: тип параметра concrete выводится для каждого варианта.
    // if constexpr проверяет на этапе компиляции, есть ли у варианта поле amount.
    return std::visit([](const auto& concrete) {
        if constexpr (requires { concrete.amount; })
        {
            return concrete.amount;
        }
        else
        {
            return Rubles{};
        }
    },
                      payment);
}

} // namespace rpg
