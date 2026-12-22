//
// ФАЙЛ quest_item.hpp
//
#pragma once

#include "base_item.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace rpg
{

// Квестовый предмет: наследник BaseItem, который нельзя экипировать
// (не реализует IEquippable). final: продолжение иерархии не предполагается.
class QuestItem final : public BaseItem
{
public:
    QuestItem();
    QuestItem(std::string_view name, double weight, double strengthLimit, std::shared_ptr<EntityType> type,
              std::string_view purpose);
    QuestItem(const QuestItem& other);
    QuestItem(const QuestItem& other, ShallowCopyTag tag);
    QuestItem(QuestItem&& other) noexcept;
    QuestItem& operator=(const QuestItem& other);
    QuestItem& operator=(QuestItem&& other) noexcept;
    ~QuestItem() noexcept override;

    [[nodiscard]] std::string_view GetPurpose() const
    {
        return m_purpose;
    }

    // Невиртуальный метод: скрывает BaseItem::GetCategory() — раннее связывание
    [[nodiscard]] std::string GetCategory() const;

    [[nodiscard]] double GetPower() const override;
    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> Clone() const override;
    [[nodiscard]] std::unique_ptr<BaseItem> ShallowCopy() const override;

private:
    std::string m_purpose{};
};

} // namespace rpg
