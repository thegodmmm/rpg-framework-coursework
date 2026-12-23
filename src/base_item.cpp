//
// ФАЙЛ base_item.cpp
//
#include "base_item.hpp"

#include "exceptions.hpp"
#include "inventory.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

namespace rpg
{

int BaseItem::NextInventoryNumber()
{
    return ++m_lastNumber;
}

int BaseItem::GetIssuedNumberCount()
{
    return m_lastNumber;
}

BaseItem::BaseItem()
    : BaseItem{ kDefaultName, kDefaultWeight, kDefaultStrengthLimit,
                std::make_shared<EntityType>("Предмет", "предмет") }
{
}

BaseItem::BaseItem(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type)
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_name{ name }
    , m_weight{ weight }
    , m_strength{ strengthLimit }
    , m_strengthLimit{ strengthLimit }
    , m_type{ std::move(type) }
{
    if (m_name.empty())
    {
        throw InvalidItemError("BaseItem: имя предмета не может быть пустым.");
    }
    if (!m_type)
    {
        throw InvalidItemError("BaseItem «" + m_name + "»: не передан тип предмета.");
    }
    if (m_weight < 0.0)
    {
        std::ostringstream out;
        out << "BaseItem «" << m_name << "»: вес " << m_weight << " не может быть отрицательным.";
        throw InvalidItemError(out.str());
    }
    if (m_strengthLimit <= 0.0)
    {
        std::ostringstream out;
        out << "BaseItem «" << m_name << "»: предел прочности " << m_strengthLimit << " должен быть больше 0.";
        throw InvalidItemError(out.str());
    }
    std::cout << "BaseItem: создан предмет «" << m_name << "» (инв. № " << m_inventoryNumber << ", вес " << m_weight
              << ", прочность " << m_strength << "/" << m_strengthLimit << ", тип «" << m_type->GetName()
              << "», цел).\n";
}

// Глубокая копия: вложенный тип создаётся заново, у копии свой экземпляр EntityType.
BaseItem::BaseItem(const BaseItem& other)
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_name{ other.m_name }
    , m_weight{ other.m_weight }
    , m_strength{ other.m_strength }
    , m_strengthLimit{ other.m_strengthLimit }
    , m_broken{ other.m_broken }
    , m_type{ other.m_type ? std::make_shared<EntityType>(*other.m_type) : nullptr }
{
    std::cout << "BaseItem(копия): предмет «" << m_name << "» скопирован глубоко (новый инв. № "
              << m_inventoryNumber;
    if (m_type)
    {
        std::cout << ", собственный тип «" << m_type->GetName() << "»";
    }
    std::cout << ").\n";
}

// Поверхностная копия: указатель на вложенный тип копируется как есть, объект типа общий.
BaseItem::BaseItem(const BaseItem& other, ShallowCopyTag)
    : m_inventoryNumber{ NextInventoryNumber() }
    , m_name{ other.m_name }
    , m_weight{ other.m_weight }
    , m_strength{ other.m_strength }
    , m_strengthLimit{ other.m_strengthLimit }
    , m_broken{ other.m_broken }
    , m_type{ other.m_type }
{
    std::cout << "BaseItem(поверхностная копия): предмет «" << m_name << "» использует общий тип «"
              << (m_type ? std::string(m_type->GetName()) : std::string("нет")) << "».\n";
}

BaseItem::BaseItem(BaseItem&& other) noexcept
    : m_inventoryNumber{ other.m_inventoryNumber }
    , m_name{ std::move(other.m_name) }
    , m_weight{ other.m_weight }
    , m_strength{ other.m_strength }
    , m_strengthLimit{ other.m_strengthLimit }
    , m_broken{ other.m_broken }
    , m_type{ std::move(other.m_type) }
{
    other.m_inventoryNumber = 0;
    other.m_name = "(перемещён)";
    other.m_weight = 0.0;
    other.m_strength = 0.0;
    other.m_strengthLimit = 0.0;
    other.m_broken = false;
    std::cout << "BaseItem(перемещение): ресурсы предмета «" << m_name << "» переданы без копирования.\n";
}

BaseItem& BaseItem::operator=(const BaseItem& other)
{
    if (this == &other)
    {
        std::cout << "BaseItem::operator=: самоприсваивание, объект не изменён.\n";
        return *this;
    }
    m_name = other.m_name;
    m_weight = other.m_weight;
    m_strength = other.m_strength;
    m_strengthLimit = other.m_strengthLimit;
    m_broken = other.m_broken;
    m_type = other.m_type ? std::make_shared<EntityType>(*other.m_type) : nullptr;
    std::cout << "BaseItem::operator=: базовая часть предмета «" << m_name << "» скопирована глубоко.\n";
    return *this;
}

BaseItem& BaseItem::operator=(BaseItem&& other) noexcept
{
    if (this == &other)
    {
        std::cout << "BaseItem::operator=(перемещение): самоприсваивание, объект не изменён.\n";
        return *this;
    }
    m_name = std::move(other.m_name);
    m_weight = other.m_weight;
    m_strength = other.m_strength;
    m_strengthLimit = other.m_strengthLimit;
    m_broken = other.m_broken;
    m_type = std::move(other.m_type);
    other.m_inventoryNumber = 0;
    other.m_name = "(перемещён)";
    other.m_weight = 0.0;
    other.m_strength = 0.0;
    other.m_strengthLimit = 0.0;
    other.m_broken = false;
    std::cout << "BaseItem::operator=(перемещение): ресурсы предмета «" << m_name << "» переданы без копирования.\n";
    return *this;
}

BaseItem::~BaseItem() noexcept
{
    std::cout << "~BaseItem: предмет «" << m_name << "» уничтожен" << (m_broken ? " (сломан)." : ".") << "\n";
}

std::string BaseItem::Header() const
{
    const std::string typeName = m_type ? std::string(m_type->GetName()) : std::string("нет типа");
    return "«" + m_name + "» [инв. № " + std::to_string(m_inventoryNumber) + ", тип «" + typeName + "»]";
}

std::string BaseItem::GetCategory() const
{
    return "предмет";
}

std::string BaseItem::Describe() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << Header() << ", вес " << m_weight << ", прочность " << m_strength << "/" << m_strengthLimit << ", "
        << (m_broken ? "сломан" : "цел");
    return out.str();
}

void BaseItem::AddTypeProperty(std::string_view name, std::string_view unit, double defaultValue, double minimum,
                               double maximum)
{
    if (!m_type)
    {
        throw InvalidItemError("BaseItem «" + m_name + "»: у предмета нет типа.");
    }
    m_type->AddProperty(name, unit, defaultValue, minimum, maximum);
}

void BaseItem::TakeFrom(const Inventory& inventory) const
{
    if (m_broken)
    {
        throw ItemBrokenError("BaseItem «" + m_name + "» сломан, его нельзя взять (правило 3).");
    }
    // this передаётся другому объекту: инвентарь проверяет именно текущий предмет
    if (!inventory.CanPut(*this))
    {
        std::ostringstream out;
        out << std::fixed << std::setprecision(1);
        out << "BaseItem «" << m_name << "» (вес " << m_weight << ") не помещается в инвентарь (правило 2).";
        throw InventoryOverflowError(out.str());
    }
    std::cout << "BaseItem: предмет «" << m_name << "» (вес " << m_weight << ") помещается в инвентарь.\n";
}

void BaseItem::Wear(double amount)
{
    if (m_broken)
    {
        throw ItemBrokenError("BaseItem «" + m_name + "» уже сломан.");
    }
    if (amount <= 0.0)
    {
        std::ostringstream out;
        out << "BaseItem «" << m_name << "»: износ " << amount << " должен быть больше 0.";
        throw InvalidItemError(out.str());
    }
    const double oldStrength = m_strength;
    m_strength -= amount;
    if (m_strength <= 0.0)
    {
        m_strength = 0.0;
        m_broken = true;
        std::cout << "BaseItem: предмет «" << m_name << "» изношен на " << amount << ", прочность стала 0, "
                  << "предмет перешёл в состояние «сломан» (правило 5).\n";
    }
    else
    {
        std::cout << "BaseItem: предмет «" << m_name << "» изношен на " << amount << ", прочность " << oldStrength
                  << " -> " << m_strength << ".\n";
    }
}

void BaseItem::Repair()
{
    if (!m_broken)
    {
        throw InvalidItemError("BaseItem «" + m_name + "» не сломан, ремонт не нужен.");
    }
    m_broken = false;
    m_strength = m_strengthLimit;
    std::cout << "BaseItem: предмет «" << m_name << "» отремонтирован, прочность " << m_strength << "/"
              << m_strengthLimit << ", состояние «цел».\n";
}

std::string BaseItem::GetStatus() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << m_name << " (вес " << m_weight << ", прочность " << m_strength << "/" << m_strengthLimit << ", "
        << (m_broken ? "сломан" : "цел") << ")";
    return out.str();
}

bool BaseItem::operator==(const BaseItem& other) const
{
    return m_name == other.m_name && m_weight == other.m_weight && m_type->GetName() == other.m_type->GetName();
}

bool BaseItem::operator<(const BaseItem& other) const
{
    if (m_name != other.m_name)
    {
        return m_name < other.m_name;
    }
    if (m_weight != other.m_weight)
    {
        return m_weight < other.m_weight;
    }
    return m_type->GetName() < other.m_type->GetName();
}

std::ostream& operator<<(std::ostream& out, const BaseItem& item)
{
    return out << item.Describe();
}

} // namespace rpg
