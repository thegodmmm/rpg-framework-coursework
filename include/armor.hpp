//
// ФАЙЛ armor.hpp
//
#pragma once

#include "base_item.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Броня — наследник BaseItem с защитой и слотом экипировки.
class Armor : public BaseItem
{
public:
    Armor();
    Armor(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type, double defense,
          std::string_view slot);
    Armor(const Armor& other);
    Armor(const Armor& other, ShallowCopyTag tag);
    Armor(Armor&& other) noexcept;
    Armor& operator=(const Armor& other);
    Armor& operator=(Armor&& other) noexcept;
    ~Armor() override;

    [[nodiscard]] double GetDefense() const
    {
        return m_defense;
    }

    [[nodiscard]] std::string_view GetSlot() const
    {
        return m_slot;
    }

    // final у метода: дальше переопределять силу брони нельзя
    [[nodiscard]] double GetPower() const final;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> Clone() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> ShallowCopy() const override;

private:
    double m_defense{ 0.0 };
    std::string m_slot{};
};

} // namespace rpg
