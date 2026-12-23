//
// ФАЙЛ base_item.hpp
//
#pragma once

#include "entity_type.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

class Inventory;

// Метка конструкторов поверхностной копии: новый объект делит вложенный тип с оригиналом.
struct ShallowCopyTag
{
};

// Абстрактная единица предмета: общее состояние (имя, вес, прочность, тип) и поведение.
// Наследники — Weapon, Armor и QuestItem; создать объект BaseItem напрямую нельзя.
class BaseItem
{
public:
    static constexpr double kDefaultWeight = 1.0;

    // Статический счётчик: следующий инвентарный номер для новой единицы
    static int NextInventoryNumber();

    // Сколько номеров уже выдано (без изменения счётчика)
    [[nodiscard]] static int GetIssuedNumberCount();

    virtual ~BaseItem() noexcept;

    [[nodiscard]] int GetInventoryNumber() const
    {
        return m_inventoryNumber;
    }

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] double GetWeight() const
    {
        return m_weight;
    }

    [[nodiscard]] double GetStrength() const
    {
        return m_strength;
    }

    [[nodiscard]] double GetStrengthLimit() const
    {
        return m_strengthLimit;
    }

    [[nodiscard]] bool IsBroken() const
    {
        return m_broken;
    }

    [[nodiscard]] const EntityType& GetType() const
    {
        return *m_type;
    }

    // Невиртуальный метод: наследники скрывают его своей версией, поэтому вызов через
    // указатель или ссылку BaseItem выбирается при компиляции (раннее связывание).
    [[nodiscard]] std::string GetCategory() const;

    // Изменить тип предмета: у поверхностной копии он общий, у глубокой — собственный;
    // нарушение правил типа (предел, дубликат, диапазон) — исключение
    void AddTypeProperty(std::string_view name, std::string_view unit, double defaultValue, double minimum,
                         double maximum);

    // Сила предмета: у оружия — урон, у брони — защита
    [[nodiscard]] virtual double GetPower() const = 0;

    // Описание предмета; наследник может дополнить или полностью заменить его
    [[nodiscard]] virtual std::string Describe() const;

    // Глубокая копия: собственный экземпляр вложенного типа
    [[nodiscard]] virtual std::unique_ptr<BaseItem> Clone() const = 0;

    // Поверхностная копия: общий вложенный тип (std::shared_ptr)
    [[nodiscard]] virtual std::unique_ptr<BaseItem> ShallowCopy() const = 0;

    // Взять предмет: сломанный предмет или нехватка вместимости — исключение
    void TakeFrom(const Inventory& inventory) const;

    // Износить предмет на прочность: при исчерпании прочности предмет ломается;
    // сломанный предмет или неположительный износ — исключение
    void Wear(double amount);

    // Починить предмет: прочность восстанавливается до предела, состояние «сломан» снимается;
    // попытка починить целый предмет — исключение
    void Repair();

    // Строка состояния: «меч (вес 6.0, прочность 5.0/5.0, цел)»
    [[nodiscard]] std::string GetStatus() const;

    // Сравнение предметов по ключу (название, вес, тип). operator== и operator<
    // используют один и тот же ключ, поэтому согласованы друг с другом.
    [[nodiscard]] bool operator==(const BaseItem& other) const;
    [[nodiscard]] bool operator<(const BaseItem& other) const;

protected:
    BaseItem();
    BaseItem(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type);
    BaseItem(const BaseItem& other);                     // глубокая копия
    BaseItem(const BaseItem& other, ShallowCopyTag tag); // поверхностная копия
    BaseItem(BaseItem&& other) noexcept;
    BaseItem& operator=(const BaseItem& other);          // глубокое присваивание
    BaseItem& operator=(BaseItem&& other) noexcept;

    // Общая часть описания: нужна наследникам, но не внешнему коду
    [[nodiscard]] std::string Header() const;

private:
    static constexpr auto kDefaultName = "предмет";
    static constexpr double kDefaultStrengthLimit = 5.0;
    inline static int m_lastNumber{ 0 };

    int m_inventoryNumber{ 0 };
    std::string m_name{};
    double m_weight{ 0.0 };
    double m_strength{ 0.0 };
    double m_strengthLimit{ 0.0 };
    bool m_broken{ false };
    std::shared_ptr<EntityType> m_type{};
};

// Свободный оператор вывода: статически выбирается по типу BaseItem,
// а внутри вызывает виртуальный Describe() — описание настоящего типа объекта.
std::ostream& operator<<(std::ostream& out, const BaseItem& item);

} // namespace rpg
