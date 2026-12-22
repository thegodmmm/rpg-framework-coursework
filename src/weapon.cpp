//
// ФАЙЛ weapon.cpp
//
#include "weapon.hpp"

#include "exceptions.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace rpg
{

Weapon::Weapon()
    : BaseItem{}
    , m_damage{ 5.0 }
    , m_damageType{ "рубящий" }
    , m_equipped{ false }
    , m_owner{}
{
    std::cout << "Weapon(): создан предмет по умолчанию «" << GetName() << "» (урон " << m_damage << ", "
              << m_damageType << ").\n";
}

Weapon::Weapon(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type,
               double damage, std::string_view damageType)
    : BaseItem{ name, weight, strengthLimit, std::move(type) }
    , m_damage{ damage }
    , m_damageType{ damageType }
    , m_equipped{ false }
    , m_owner{}
{
    if (m_damage < 0.0)
    {
        std::ostringstream out;
        out << "Weapon «" << GetName() << "»: урон " << m_damage << " не может быть отрицательным.";
        throw InvalidItemError(out.str());
    }
    if (m_damageType.empty())
    {
        throw InvalidItemError("Weapon «" + std::string(GetName()) + "»: тип урона не может быть пустым.");
    }
    std::cout << "Weapon(): создан предмет «" << GetName() << "» (урон " << m_damage << ", " << m_damageType << ").\n";
}

Weapon::Weapon(const Weapon& other)
    : BaseItem{ other }
    , m_damage{ other.m_damage }
    , m_damageType{ other.m_damageType }
    , m_equipped{ other.m_equipped }
    , m_owner{ other.m_owner }
{
    std::cout << "Weapon(копия): создан предмет «" << GetName() << "» с уроном " << m_damage << ".\n";
}

Weapon::Weapon(const Weapon& other, ShallowCopyTag tag)
    : BaseItem{ other, tag }
    , m_damage{ other.m_damage }
    , m_damageType{ other.m_damageType }
    , m_equipped{ other.m_equipped }
    , m_owner{ other.m_owner }
{
    std::cout << "Weapon(поверхностная копия): создан предмет «" << GetName() << "» с уроном " << m_damage << ".\n";
}

Weapon::Weapon(Weapon&& other) noexcept
    : BaseItem{ std::move(other) }
    , m_damage{ other.m_damage }
    , m_damageType{ std::move(other.m_damageType) }
    , m_equipped{ other.m_equipped }
    , m_owner{ std::move(other.m_owner) }
{
    other.m_damage = 0.0;
    other.m_damageType.clear();
    other.m_equipped = false;
    other.m_owner.clear();
    std::cout << "Weapon(перемещение): предмет «" << GetName() << "» перемещён.\n";
}

Weapon& Weapon::operator=(const Weapon& other)
{
    if (this == &other)
    {
        std::cout << "Weapon::operator=: самоприсваивание, объект не изменён.\n";
        return *this;
    }
    BaseItem::operator=(other);
    m_damage = other.m_damage;
    m_damageType = other.m_damageType;
    m_equipped = other.m_equipped;
    m_owner = other.m_owner;
    std::cout << "Weapon::operator=(копия): предмет «" << GetName() << "» получил урон " << m_damage << ".\n";
    return *this;
}

Weapon& Weapon::operator=(Weapon&& other) noexcept
{
    if (this == &other)
    {
        std::cout << "Weapon::operator=(перемещение): самоприсваивание, объект не изменён.\n";
        return *this;
    }
    BaseItem::operator=(std::move(other));
    m_damage = other.m_damage;
    m_damageType = std::move(other.m_damageType);
    m_equipped = other.m_equipped;
    m_owner = std::move(other.m_owner);
    other.m_damage = 0.0;
    other.m_damageType.clear();
    other.m_equipped = false;
    other.m_owner.clear();
    std::cout << "Weapon::operator=(перемещение): предмет «" << GetName() << "» получил урон " << m_damage << ".\n";
    return *this;
}

Weapon::~Weapon() noexcept
{
    std::cout << "~Weapon: предмет «" << GetName() << "» (урон " << m_damage << ") уничтожается.\n";
}

std::string Weapon::GetCategory() const
{
    return "оружие";
}

std::string_view Weapon::GetEquipmentSlot() const
{
    return "правая рука";
}

void Weapon::Equip(std::string_view owner)
{
    if (IsBroken())
    {
        throw ItemBrokenError("Weapon «" + std::string(GetName()) + "»: сломанный предмет нельзя экипировать.");
    }
    if (m_equipped)
    {
        throw EquipmentError("Weapon «" + std::string(GetName()) + "»: уже экипирован на " + m_owner + ".");
    }
    if (owner.empty())
    {
        throw InvalidItemError("Weapon «" + std::string(GetName()) + "»: не указан владелец.");
    }
    m_equipped = true;
    m_owner = owner;
    std::cout << "Weapon: «" << GetName() << "» экипирован на " << m_owner << " (слот «правая рука»).\n";
}

void Weapon::Unequip()
{
    if (!m_equipped)
    {
        throw EquipmentError("Weapon «" + std::string(GetName()) + "»: предмет не экипирован.");
    }
    std::cout << "Weapon: «" << GetName() << "» снят с " << m_owner << ".\n";
    m_equipped = false;
    m_owner.clear();
}

bool Weapon::IsEquipped() const
{
    return m_equipped;
}

double Weapon::GetPower() const
{
    return m_damage;
}

std::string Weapon::Describe() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << BaseItem::Describe() << ", урон " << m_damage << " (" << m_damageType << ")";
    return out.str();
}

std::unique_ptr<BaseItem> Weapon::Clone() const
{
    return std::make_unique<Weapon>(*this);
}

std::unique_ptr<BaseItem> Weapon::ShallowCopy() const
{
    return std::make_unique<Weapon>(*this, ShallowCopyTag{});
}

} // namespace rpg
