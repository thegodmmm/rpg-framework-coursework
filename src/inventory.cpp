//
// ФАЙЛ inventory.cpp
//
#include "inventory.hpp"

#include "item.hpp"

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

double Inventory::GetTotalWeight() const
{
    double total = 0.0;
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        total += m_items[i]->GetWeight();
    }
    return total;
}

bool Inventory::CanPut(const Item& item) const
{
    return GetTotalWeight() + item.GetWeight() <= m_capacity;
}

bool Inventory::Put(Item* item)
{
    if (item == nullptr)
    {
        std::cout << "[Отказ] Инвентарь: нельзя положить пустой указатель.\n";
        return false;
    }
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
        if (m_items[i] == item)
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

bool Inventory::Take(Item* item)
{
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (m_items[i] == item)
        {
            for (std::size_t j = i + 1; j < m_itemCount; ++j)
            {
                m_items[j - 1] = m_items[j];
            }
            --m_itemCount;
            m_items[m_itemCount] = nullptr;
            std::cout << "Inventory: предмет «" << item->GetName() << "» изъят, суммарный вес "
                      << GetTotalWeight() << ".\n";
            return true;
        }
    }
    std::cout << "[Отказ] Инвентарь: предмета в инвентаре нет.\n";
    return false;
}

std::string Inventory::GetContents() const
{
    if (m_itemCount == 0)
    {
        return "пусто";
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    for (std::size_t i = 0; i < m_itemCount; ++i)
    {
        if (i > 0)
        {
            out << ", ";
        }
        out << m_items[i]->GetName();
    }
    out << " (вес " << GetTotalWeight() << ")";
    return out.str();
}

} // namespace rpg
