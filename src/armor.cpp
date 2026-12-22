//
// ФАЙЛ armor.cpp
//
#include "armor.hpp"

#include "exceptions.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace rpg
{

Armor::Armor()
    : BaseItem{ "броня", 8.0, 10.0, std::make_shared<EntityType>("Броня", "предмет") }
    , m_defense{ 3.0 }
    , m_slot{ "корпус" }
    , m_equipped{ false }
    , m_owner{}
{
    std::cout << "Armor(): создана броня по умолчанию «" << GetName() << "» (защита " << m_defense << ", слот «"
              << m_slot << "»).\n";
}

Armor::Armor(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type,
             double defense, std::string_view slot)
    : BaseItem{ name, weight, strengthLimit, std::move(type) }
    , m_defense{ defense }
    , m_slot{ slot }
    , m_equipped{ false }
    , m_owner{}
{
    if (m_defense < 0.0)
    {
        std::ostringstream out;
        out << "Armor «" << GetName() << "»: защита " << m_defense << " не может быть отрицательной.";
        throw InvalidItemError(out.str());
    }
    if (m_slot.empty())
    {
        throw InvalidItemError("Armor «" + std::string(GetName()) + "»: слот экипировки не может быть пустым.");
    }
    std::cout << "Armor(): создана броня «" << GetName() << "» (защита " << m_defense << ", слот «" << m_slot
              << "»).\n";
}

Armor::Armor(const Armor& other)
    : BaseItem{ other }
    , m_defense{ other.m_defense }
    , m_slot{ other.m_slot }
    , m_equipped{ other.m_equipped }
    , m_owner{ other.m_owner }
{
    std::cout << "Armor(копия): создана броня «" << GetName() << "» с защитой " << m_defense << ".\n";
}

Armor::Armor(const Armor& other, ShallowCopyTag tag)
    : BaseItem{ other, tag }
    , m_defense{ other.m_defense }
    , m_slot{ other.m_slot }
    , m_equipped{ other.m_equipped }
    , m_owner{ other.m_owner }
{
    std::cout << "Armor(поверхностная копия): создана броня «" << GetName() << "» с защитой " << m_defense << ".\n";
}

Armor::Armor(Armor&& other) noexcept
    : BaseItem{ std::move(other) }
    , m_defense{ other.m_defense }
    , m_slot{ std::move(other.m_slot) }
    , m_equipped{ other.m_equipped }
    , m_owner{ std::move(other.m_owner) }
{
    other.m_defense = 0.0;
    other.m_slot.clear();
    other.m_equipped = false;
    other.m_owner.clear();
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
    m_equipped = other.m_equipped;
    m_owner = other.m_owner;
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
    m_equipped = other.m_equipped;
    m_owner = std::move(other.m_owner);
    other.m_defense = 0.0;
    other.m_slot.clear();
    other.m_equipped = false;
    other.m_owner.clear();
    std::cout << "Armor::operator=(перемещение): броня «" << GetName() << "» получила защиту " << m_defense << ".\n";
    return *this;
}

Armor::~Armor() noexcept
{
    std::cout << "~Armor: броня «" << GetName() << "» (защита " << m_defense << ") уничтожается.\n";
}

std::string Armor::GetCategory() const
{
    return "броня";
}

std::string_view Armor::GetEquipmentSlot() const
{
    return m_slot;
}

void Armor::Equip(std::string_view owner)
{
    if (IsBroken())
    {
        throw ItemBrokenError("Armor «" + std::string(GetName()) + "»: сломанную броню нельзя экипировать.");
    }
    if (m_equipped)
    {
        throw EquipmentError("Armor «" + std::string(GetName()) + "»: уже экипирована на " + m_owner + ".");
    }
    if (owner.empty())
    {
        throw InvalidItemError("Armor «" + std::string(GetName()) + "»: не указан владелец.");
    }
    m_equipped = true;
    m_owner = owner;
    std::cout << "Armor: «" << GetName() << "» экипирована на " << m_owner << " (слот «" << m_slot << "»).\n";
}

void Armor::Unequip()
{
    if (!m_equipped)
    {
        throw EquipmentError("Armor «" + std::string(GetName()) + "»: предмет не экипирован.");
    }
    std::cout << "Armor: «" << GetName() << "» снята с " << m_owner << ".\n";
    m_equipped = false;
    m_owner.clear();
}

bool Armor::IsEquipped() const
{
    return m_equipped;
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
