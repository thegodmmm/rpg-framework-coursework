//
// ФАЙЛ weapon.cpp
//
#include "weapon.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace rpg
{

Weapon::Weapon()
    : BaseItem{}
    , m_damage{ 5.0 }
    , m_damageType{ "рубящий" }
{
    std::cout << "Weapon(): создан предмет по умолчанию «" << GetName() << "» (урон " << m_damage << ", "
              << m_damageType << ").\n";
}

Weapon::Weapon(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type,
               double damage, std::string_view damageType)
    : BaseItem{ name, weight, strengthLimit, std::move(type) }
    , m_damage{ damage }
    , m_damageType{ damageType }
{
    if (m_damage < 0.0)
    {
        std::cout << "[Ошибка] Weapon «" << GetName() << "»: урон " << m_damage << " отрицательный, принят 0.\n";
        m_damage = 0.0;
    }
    if (m_damageType.empty())
    {
        std::cout << "[Ошибка] Weapon «" << GetName() << "»: тип урона не задан, принят «рубящий».\n";
        m_damageType = "рубящий";
    }
    std::cout << "Weapon(): создан предмет «" << GetName() << "» (урон " << m_damage << ", " << m_damageType << ").\n";
}

Weapon::Weapon(const Weapon& other)
    : BaseItem{ other }
    , m_damage{ other.m_damage }
    , m_damageType{ other.m_damageType }
{
    std::cout << "Weapon(копия): создан предмет «" << GetName() << "» с уроном " << m_damage << ".\n";
}

Weapon::Weapon(const Weapon& other, ShallowCopyTag tag)
    : BaseItem{ other, tag }
    , m_damage{ other.m_damage }
    , m_damageType{ other.m_damageType }
{
    std::cout << "Weapon(поверхностная копия): создан предмет «" << GetName() << "» с уроном " << m_damage << ".\n";
}

Weapon::Weapon(Weapon&& other) noexcept
    : BaseItem{ std::move(other) }
    , m_damage{ other.m_damage }
    , m_damageType{ std::move(other.m_damageType) }
{
    other.m_damage = 0.0;
    other.m_damageType.clear();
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
    other.m_damage = 0.0;
    other.m_damageType.clear();
    std::cout << "Weapon::operator=(перемещение): предмет «" << GetName() << "» получил урон " << m_damage << ".\n";
    return *this;
}

Weapon::~Weapon()
{
    std::cout << "~Weapon: предмет «" << GetName() << "» (урон " << m_damage << ") уничтожается.\n";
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
