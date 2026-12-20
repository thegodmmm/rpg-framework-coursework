//
// ФАЙЛ item.hpp
//
#pragma once

#include <string>
#include <string_view>

namespace rpg
{

class Inventory;

// Предмет — экземпляр сущности вида «Предмет» (меч, щит, сундук).
// Существует сам по себе: создаётся вне инвентаря и им же не уничтожается.
class Item
{
public:
    static constexpr double kDefaultWeight = 1.0;

    Item(std::string_view name, double weight, double strengthLimit);
    Item();
    Item(const Item&)            = delete;
    Item& operator=(const Item&) = delete;
    ~Item();

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] double GetWeight() const
    {
        return m_weight;
    }

    [[nodiscard]] double GetStrength() const
    {
        return m_strength;
    }

    [[nodiscard]] double GetStrengthLimit() const
    {
        return m_strengthLimit;
    }

    [[nodiscard]] bool IsBroken() const
    {
        return m_broken;
    }

    // Взять предмет: предмет должен быть цел и помещаться в инвентарь персонажа
    [[nodiscard]] bool TakeFrom(const Inventory& inventory) const;

    // Износить предмет на прочность: при исчерпании прочности предмет ломается
    bool Wear(double amount);

    // Починить предмет: прочность восстанавливается до предела, состояние «сломан» снимается
    bool Repair();

    // Строка состояния: «меч (вес 6.0, прочность 5.0/5.0, цел)»
    [[nodiscard]] std::string GetStatus() const;

private:
    static constexpr auto kDefaultName = "предмет";
    static constexpr double kDefaultStrengthLimit = 5.0;

    std::string m_name{};
    double m_weight{ 0.0 };
    double m_strength{ 0.0 };
    double m_strengthLimit{ 0.0 };
    bool m_broken{ false };
};

} // namespace rpg
