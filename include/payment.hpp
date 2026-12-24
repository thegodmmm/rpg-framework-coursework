//
// ФАЙЛ payment.hpp
//
#pragma once

#include "rubles.hpp"

#include <string>
#include <variant>

namespace rpg
{

// Способы погашения штрафа: наличными, картой или списанием (например, сотруднику гильдии).
// Набор способов фиксирован, а операции добавляются — поэтому std::variant, а не иерархия классов.
struct Cash
{
    Rubles amount{};
};

struct Card
{
    Rubles amount{};
    std::string lastDigits{};
};

struct Waiver
{
    std::string reason{};
};

// Значение всегда хранит ровно один из трёх вариантов
using Payment = std::variant<Cash, Card, Waiver>;

// Текст о способе оплаты: std::visit вызывает лямбду, подходящую к фактическому типу значения
[[nodiscard]] std::string DescribePayment(const Payment& payment);

// Сколько денег реально поступило: у списания суммы нет, оно не платит ничего
[[nodiscard]] Rubles PaidAmount(const Payment& payment);

} // namespace rpg
