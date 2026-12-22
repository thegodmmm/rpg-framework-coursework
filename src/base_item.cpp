//
// ФАЙЛ base_item.cpp
//
#include "base_item.hpp"

#include "inventory.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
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
    , m_type{ type ? std::move(type) : std::make_shared<EntityType>("Предмет", "предмет") }
{
    if (m_weight < 0.0)
    {
        std::cout << "[Ошибка] BaseItem «" << m_name << "»: вес " << m_weight << " отрицательный, принят 0.\n";
        m_weight = 0.0;
    }
    if (m_strengthLimit <= 0.0)
    {
        std::cout << "[Ошибка] BaseItem «" << m_name << "»: предел прочности " << m_strengthLimit
                  << " должен быть больше 0, принят " << kDefaultStrengthLimit << ".\n";
        m_strengthLimit = kDefaultStrengthLimit;
        m_strength = kDefaultStrengthLimit;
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

BaseItem::~BaseItem()
{
    std::cout << "~BaseItem: предмет «" << m_name << "» уничтожен" << (m_broken ? " (сломан)." : ".") << "\n";
}

std::string BaseItem::Header() const
{
    const std::string typeName = m_type ? std::string(m_type->GetName()) : std::string("нет типа");
    return "«" + m_name + "» [инв. № " + std::to_string(m_inventoryNumber) + ", тип «" + typeName + "»]";
}

std::string BaseItem::Describe() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << Header() << ", вес " << m_weight << ", прочность " << m_strength << "/" << m_strengthLimit << ", "
        << (m_broken ? "сломан" : "цел");
    return out.str();
}

bool BaseItem::AddTypeProperty(std::string_view name, std::string_view unit, double defaultValue, double minimum,
                               double maximum)
{
    if (!m_type)
    {
        std::cout << "[Отказ] BaseItem «" << m_name << "»: у предмета нет типа.\n";
        return false;
    }
    return m_type->AddProperty(name, unit, defaultValue, minimum, maximum);
}

bool BaseItem::TakeFrom(const Inventory& inventory) const
{
    if (m_broken)
    {
        std::cout << "[Отказ] BaseItem «" << m_name << "» сломан, его нельзя взять (правило 3).\n";
        return false;
    }
    // this передаётся другому объекту: инвентарь проверяет именно текущий предмет
    if (inventory.CanPut(*this))
    {
        std::cout << "BaseItem: предмет «" << m_name << "» (вес " << m_weight << ") помещается в инвентарь.\n";
        return true;
    }
    std::cout << "[Отказ] BaseItem «" << m_name << "» (вес " << m_weight
              << ") не помещается в инвентарь (правило 2).\n";
    return false;
}

bool BaseItem::Wear(double amount)
{
    if (m_broken)
    {
        std::cout << "[Отказ] BaseItem «" << m_name << "» уже сломан.\n";
        return false;
    }
    if (amount <= 0.0)
    {
        std::cout << "[Отказ] BaseItem «" << m_name << "»: износ должен быть больше 0.\n";
        return false;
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
    return true;
}

bool BaseItem::Repair()
{
    if (!m_broken)
    {
        std::cout << "[Отказ] BaseItem «" << m_name << "» не сломан, ремонт не нужен.\n";
        return false;
    }
    m_broken = false;
    m_strength = m_strengthLimit;
    std::cout << "BaseItem: предмет «" << m_name << "» отремонтирован, прочность " << m_strength << "/"
              << m_strengthLimit << ", состояние «цел».\n";
    return true;
}

std::string BaseItem::GetStatus() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << m_name << " (вес " << m_weight << ", прочность " << m_strength << "/" << m_strengthLimit << ", "
        << (m_broken ? "сломан" : "цел") << ")";
    return out.str();
}

} // namespace rpg
