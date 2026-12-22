//
// ФАЙЛ quest_item.cpp
//
#include "quest_item.hpp"

#include "exceptions.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace rpg
{

QuestItem::QuestItem()
    : BaseItem{ "квестовый предмет", 0.5, 3.0, std::make_shared<EntityType>("Квестовый предмет", "предмет") }
    , m_purpose{ "сюжет" }
{
    std::cout << "QuestItem(): создан квестовый предмет «" << GetName() << "» (назначение «" << m_purpose << "»).\n";
}

QuestItem::QuestItem(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type,
                     std::string_view purpose)
    : BaseItem{ name, weight, strengthLimit, std::move(type) }
    , m_purpose{ purpose }
{
    if (m_purpose.empty())
    {
        throw InvalidItemError("QuestItem «" + std::string(GetName()) + "»: назначение не может быть пустым.");
    }
    std::cout << "QuestItem(): создан квестовый предмет «" << GetName() << "» (назначение «" << m_purpose << "»).\n";
}

QuestItem::QuestItem(const QuestItem& other)
    : BaseItem{ other }
    , m_purpose{ other.m_purpose }
{
    std::cout << "QuestItem(копия): создан квестовый предмет «" << GetName() << "».\n";
}

QuestItem::QuestItem(const QuestItem& other, ShallowCopyTag tag)
    : BaseItem{ other, tag }
    , m_purpose{ other.m_purpose }
{
    std::cout << "QuestItem(поверхностная копия): создан квестовый предмет «" << GetName() << "».\n";
}

QuestItem::QuestItem(QuestItem&& other) noexcept
    : BaseItem{ std::move(other) }
    , m_purpose{ std::move(other.m_purpose) }
{
    other.m_purpose.clear();
    std::cout << "QuestItem(перемещение): квестовый предмет «" << GetName() << "» перемещён.\n";
}

QuestItem& QuestItem::operator=(const QuestItem& other)
{
    if (this == &other)
    {
        std::cout << "QuestItem::operator=: самоприсваивание, объект не изменён.\n";
        return *this;
    }
    BaseItem::operator=(other);
    m_purpose = other.m_purpose;
    std::cout << "QuestItem::operator=(копия): квестовый предмет «" << GetName() << "» скопирован.\n";
    return *this;
}

QuestItem& QuestItem::operator=(QuestItem&& other) noexcept
{
    if (this == &other)
    {
        std::cout << "QuestItem::operator=(перемещение): самоприсваивание, объект не изменён.\n";
        return *this;
    }
    BaseItem::operator=(std::move(other));
    m_purpose = std::move(other.m_purpose);
    other.m_purpose.clear();
    std::cout << "QuestItem::operator=(перемещение): квестовый предмет «" << GetName() << "» перемещён.\n";
    return *this;
}

QuestItem::~QuestItem() noexcept
{
    std::cout << "~QuestItem: квестовый предмет «" << GetName() << "» уничтожается.\n";
}

std::string QuestItem::GetCategory() const
{
    return "квестовый предмет";
}

double QuestItem::GetPower() const
{
    return 0.0;
}

std::string QuestItem::Describe() const
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1);
    out << "Квестовый предмет " << Header() << ", назначение «" << m_purpose << "», вес " << GetWeight()
        << ", прочность " << GetStrength() << "/" << GetStrengthLimit() << ", " << (IsBroken() ? "сломан" : "цел");
    return out.str();
}

std::unique_ptr<BaseItem> QuestItem::Clone() const
{
    return std::make_unique<QuestItem>(*this);
}

std::unique_ptr<BaseItem> QuestItem::ShallowCopy() const
{
    return std::make_unique<QuestItem>(*this, ShallowCopyTag{});
}

} // namespace rpg
