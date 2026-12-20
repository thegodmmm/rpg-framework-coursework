//
// ФАЙЛ inventory.hpp
//
#pragma once

#include <cstddef>
#include <string>

namespace rpg
{

class Item;

// Инвентарь персонажа: хранит ссылки на предметы, которые созданы вне инвентаря.
// Предметы — агрегированные части: инвентарь не создаёт их и не уничтожает.
class Inventory
{
public:
    static constexpr std::size_t kMaxItems = 16;

    explicit Inventory(double capacity);
    Inventory()  = delete;
    ~Inventory();

    [[nodiscard]] double GetCapacity() const
    {
        return m_capacity;
    }

    [[nodiscard]] std::size_t GetItemCount() const
    {
        return m_itemCount;
    }

    [[nodiscard]] double GetTotalWeight() const;

    // Проверка правила 2: суммарный вес после добавления не больше вместимости
    [[nodiscard]] bool CanPut(const Item& item) const;

    // Положить предмет: false — если предмет null, уже лежит здесь или не хватает вместимости
    bool Put(Item* item);

    // Изъять предмет: false — если предмета нет в инвентаре
    bool Take(Item* item);

    // Названия лежащих предметов в виде строки «меч, щит»
    [[nodiscard]] std::string GetContents() const;

private:
    double m_capacity{ 0.0 };
    std::size_t m_itemCount{ 0 };
    Item* m_items[kMaxItems]{};
};

} // namespace rpg
