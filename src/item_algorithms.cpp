//
// ФАЙЛ item_algorithms.cpp
//
#include "item_algorithms.hpp"

#include "base_item.hpp"

#include <algorithm>
#include <iterator>
#include <ranges>

namespace rpg
{

const BaseItem* LightestItem(const ItemList& items)
{
    const auto lightest = std::ranges::min_element(items, [](const auto& left, const auto& right) {
        return left->GetWeight() < right->GetWeight();
    });
    return lightest != items.end() ? lightest->get() : nullptr;
}

const BaseItem* HeaviestItem(const ItemList& items)
{
    const auto heaviest = std::ranges::max_element(items, [](const auto& left, const auto& right) {
        return left->GetWeight() < right->GetWeight();
    });
    return heaviest != items.end() ? heaviest->get() : nullptr;
}

const BaseItem* FindFirstBroken(const ItemList& items)
{
    const auto found = std::ranges::find_if(items, [](const auto& item) { return item->IsBroken(); });
    return found != items.end() ? found->get() : nullptr;
}

bool HasBroken(const ItemList& items)
{
    return std::ranges::any_of(items, [](const auto& item) { return item->IsBroken(); });
}

std::vector<const BaseItem*> CopyFund(const ItemList& items)
{
    std::vector<const BaseItem*> copies;
    copies.reserve(items.size());
    // Копируются только наблюдающие указатели: фонд остаётся единственным владельцем предметов.
    // Представление-преобразование лениво отдаёт указатели, а std::ranges::copy переносит их в вектор.
    auto observers = items | std::views::transform([](const auto& item) { return item.get(); });
    std::ranges::copy(observers, std::back_inserter(copies));
    return copies;
}

std::vector<const BaseItem*> CopyBroken(const ItemList& items)
{
    const std::vector<const BaseItem*> all = CopyFund(items);
    std::vector<const BaseItem*> broken;
    std::ranges::copy_if(all, std::back_inserter(broken), [](const BaseItem* item) { return item->IsBroken(); });
    return broken;
}

std::vector<std::string> NamesWithPowerAbove(const ItemList& items, double minPower)
{
    // Представление ничего не копирует: фильтр и преобразование выполнятся при обходе
    auto names = items
        | std::views::filter([minPower](const auto& item) { return item->GetPower() > minPower; })
        | std::views::transform([](const auto& item) { return std::string{ item->GetName() }; });
    std::vector<std::string> result;
    std::ranges::copy(names, std::back_inserter(result));
    return result;
}

void SortByPower(ItemList& items)
{
    // Правило сравнения отвечает на вопрос «левый строго меньше правого?»
    std::ranges::sort(items, [](const auto& left, const auto& right) {
        if (left->GetPower() != right->GetPower())
        {
            return left->GetPower() < right->GetPower();
        }
        return left->GetName() < right->GetName();
    });
}

std::size_t RemoveBroken(ItemList& items)
{
    // std::erase_if = remove_if + erase: оставшиеся элементы сдвигаются в начало, хвост удаляется
    return std::erase_if(items, [](const auto& item) { return item->IsBroken(); });
}

} // namespace rpg
