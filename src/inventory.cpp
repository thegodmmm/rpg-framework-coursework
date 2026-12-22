//
// ФАЙЛ inventory.cpp
//
#include "inventory.hpp"

#include "base_item.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace rpg
{

Inventory::Inventory(double capacity)
    : m_capacity{ capacity }
{
    if (m_capacity < 0.0)
    {
        std::cout << "[Ошибка] Инвентарь: вместимость " << m_capacity << " отрицательная, принята 0.\n";
        m_capacity = 0.0;
    }
    std::cout << "Inventory: создан инвентарь вместимостью " << m_capacity << ".\n";
}

Inventory::~Inventory()
{
    std::cout << "~Inventory: инвентарь уничтожен, предметы не удаляются (их создали снаружи).\n";
}

void Inventory::PruneExpired()
{
    std::size_t write = 0;
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (!m_items[i].expired())
        {
            if (write != i)
            {
                m_items[write] = m_items[i];
            }
            ++write;
        }
    }
    for (std::size_t i = write; i < m_itemCount; ++i)
    {
        m_items[i].reset();
    }
    m_itemCount = write;
}

double Inventory::GetTotalWeight() const
{
    double total = 0.0;
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (std::shared_ptr<BaseItem> item = m_items[i].lock())
        {
            total += item->GetWeight();
        }
    }
    return total;
}

std::size_t Inventory::GetItemCount() const
{
    std::size_t count = 0;
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (!m_items[i].expired())
        {
            ++count;
        }
    }
    return count;
}

bool Inventory::CanPut(const BaseItem& item) const
{
    return GetTotalWeight() + item.GetWeight() <= m_capacity;
}

bool Inventory::Put(const std::shared_ptr<BaseItem>& item)
{
    if (!item)
    {
        std::cout << "[Отказ] Инвентарь: нельзя положить пустой указатель.\n";
        return false;
    }
    PruneExpired();
    if (m_itemCount >= kMaxItems)
    {
        std::cout << "[Отказ] Инвентарь: достигнут предел " << kMaxItems << " предметов.\n";
        return false;
    }
    if (!CanPut(*item))
    {
        std::cout << "[Отказ] Инвентарь: суммарный вес " << GetTotalWeight() << " + " << item->GetWeight() << " = "
                  << (GetTotalWeight() + item->GetWeight()) << " превышает вместимость " << m_capacity
                  << " (правило 2).\n";
        return false;
    }
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (m_items[i].lock() == item)
        {
            std::cout << "[Отказ] Инвентарь: предмет «" << item->GetName() << "» уже лежит здесь.\n";
            return false;
        }
    }
    m_items[m_itemCount] = item;
    ++m_itemCount;
    std::cout << "Inventory: предмет «" << item->GetName() << "» положен, суммарный вес " << GetTotalWeight()
              << " из " << m_capacity << ".\n";
    return true;
}

bool Inventory::Take(const std::shared_ptr<BaseItem>& item)
{
    if (!item)
    {
        std::cout << "[Отказ] Инвентарь: предмета в инвентаре нет.\n";
        return false;
    }
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (m_items[i].lock() == item)
        {
            for (std::size_t j = i + 1; j < m_itemCount; ++j)
            {
                m_items[j - 1] = m_items[j];
            }
            --m_itemCount;
            m_items[m_itemCount].reset();
            std::cout << "Inventory: предмет «" << item->GetName() << "» изъят, суммарный вес "
                      << GetTotalWeight() << ".\n";
            return true;
        }
    }
    PruneExpired();
    std::cout << "[Отказ] Инвентарь: предмета в инвентаре нет.\n";
    return false;
}

std::string Inventory::GetContents() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    bool hasItems = false;
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (std::shared_ptr<BaseItem> item = m_items[i].lock())
        {
            if (hasItems)
            {
                out << ", ";
            }
            out << item->GetName();
            hasItems = true;
        }
    }
    if (!hasItems)
    {
        return "пусто";
    }
    out << " (вес " << GetTotalWeight() << ")";
    return out.str();
}

} // namespace rpg
