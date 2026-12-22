//
// ФАЙЛ inventory.hpp
//
#pragma once

#include <cstddef>
#include <memory>
#include <string>

namespace rpg
{

class BaseItem;

// Инвентарь персонажа: наблюдает за предметами, которые созданы вне инвентаря (std::weak_ptr).
// Предметы — агрегированные части: инвентарь не создаёт их, не владеет ими и не уничтожает.
class Inventory
{
public:
    static constexpr std::size_t kMaxItems = 16;

    explicit Inventory(double capacity);
    Inventory()  = delete;
    ~Inventory() noexcept;

    [[nodiscard]] double GetCapacity() const
    {
        return m_capacity;
    }

    [[nodiscard]] std::size_t GetItemCount() const;

    [[nodiscard]] double GetTotalWeight() const;

    // Проверка правила 2: суммарный вес после добавления не больше вместимости
    [[nodiscard]] bool CanPut(const BaseItem& item) const;

    // Положить предмет; пустой указатель, дубликат, предел или нехватка вместимости — исключение
    void Put(const std::shared_ptr<BaseItem>& item);

    // Изъять предмет; если предмета нет в инвентаре — исключение
    void Take(const std::shared_ptr<BaseItem>& item);

    // Названия лежащих предметов в виде строки «меч, щит (вес 11.0)»
    [[nodiscard]] std::string GetContents() const;

private:
    // Убрать записи о предметах, которые уже уничтожены их владельцами
    void PruneExpired();

    double m_capacity{ 0.0 };
    std::size_t m_itemCount{ 0 };
    std::weak_ptr<BaseItem> m_items[kMaxItems]{};
};

} // namespace rpg
