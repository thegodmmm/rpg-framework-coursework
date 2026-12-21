//
// ФАЙЛ armor.cpp
//
#include "armor.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace rpg
{

Armor::Armor()
    : BaseItem{ "броня", 8.0, 10.0, std::make_shared<EntityType>("Броня", "предмет") }
    , m_defense{ 3.0 }
    , m_slot{ "корпус" }
{
    std::cout << "Armor(): создана броня по умолчанию «" << GetName() << "» (защита " << m_defense << ", слот «"
              << m_slot << "»).\n";
}

Armor::Armor(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type,
             double defense, std::string_view slot)
    : BaseItem{ name, weight, strengthLimit, std::move(type) }
    , m_defense{ defense }
    , m_slot{ slot }
{
    if (m_defense < 0.0)
    {
        std::cout << "[Ошибка] Armor «" << GetName() << "»: защита " << m_defense << " отрицательная, принята 0.\n";
        m_defense = 0.0;
    }
    if (m_slot.empty())
    {
        std::cout << "[Ошибка] Armor «" << GetName() << "»: слот не задан, принят «корпус».\n";
        m_slot = "корпус";
    }
    std::cout << "Armor(): создана броня «" << GetName() << "» (защита " << m_defense << ", слот «" << m_slot
              << "»).\n";
}

Armor::Armor(const Armor& other)
    : BaseItem{ other }
    , m_defense{ other.m_defense }
    , m_slot{ other.m_slot }
{
    std::cout << "Armor(копия): создана броня «" << GetName() << "» с защитой " << m_defense << ".\n";
}

Armor::Armor(const Armor& other, ShallowCopyTag tag)
    : BaseItem{ other, tag }
    , m_defense{ other.m_defense }
    , m_slot{ other.m_slot }
{
    std::cout << "Armor(поверхностная копия): создана броня «" << GetName() << "» с защитой " << m_defense << ".\n";
}

Armor::Armor(Armor&& other) noexcept
    : BaseItem{ std::move(other) }
    , m_defense{ other.m_defense }
    , m_slot{ std::move(other.m_slot) }
{
    other.m_defense = 0.0;
    other.m_slot.clear();
    std::cout << "Armor(перемещение): броня «" << GetName() << "» перемещена.\n";
}

Armor& Armor::operator=(const Armor& other)
{
    if (this == &other)
    {
        std::cout << "Armor::operator=: самоприсваивание, объект не изменён.\n";
        return *this;
    }
    BaseItem::operator=(other);
    m_defense = other.m_defense;
    m_slot = other.m_slot;
    std::cout << "Armor::operator=(копия): броня «" << GetName() << "» получила защиту " << m_defense << ".\n";
    return *this;
}

Armor& Armor::operator=(Armor&& other) noexcept
{
    if (this == &other)
    {
        std::cout << "Armor::operator=(перемещение): самоприсваивание, объект не изменён.\n";
        return *this;
    }
    BaseItem::operator=(std::move(other));
    m_defense = other.m_defense;
    m_slot = std::move(other.m_slot);
    other.m_defense = 0.0;
    other.m_slot.clear();
    std::cout << "Armor::operator=(перемещение): броня «" << GetName() << "» получила защиту " << m_defense << ".\n";
    return *this;
}

Armor::~Armor()
{
    std::cout << "~Armor: броня «" << GetName() << "» (защита " << m_defense << ") уничтожается.\n";
}

double Armor::GetPower() const
{
    return m_defense;
}

// Переопределение без вызова BaseItem::Describe(): наследник пользуется protected-методом Header() напрямую.
std::string Armor::Describe() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << "Броня " << Header() << ", защита " << m_defense << ", слот «" << m_slot << "», вес " << GetWeight()
        << ", прочность " << GetStrength() << "/" << GetStrengthLimit() << ", " << (IsBroken() ? "сломана" : "цела");
    return out.str();
}

std::unique_ptr<BaseItem> Armor::Clone() const
{
    return std::make_unique<Armor>(*this);
}

std::unique_ptr<BaseItem> Armor::ShallowCopy() const
{
    return std::make_unique<Armor>(*this, ShallowCopyTag{});
}

} // namespace rpg
