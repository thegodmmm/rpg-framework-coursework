//
// ФАЙЛ item_storage.hpp
//
#pragma once

#include "equippable.hpp"
#include "exceptions.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace rpg
{

// Склад экипируемых предметов: тип T обязан быть наследником интерфейса IEquippable.
// Шаблон целиком в заголовке: компилятору нужен весь текст для каждого типа T.
template <typename T>
    requires std::derived_from<T, IEquippable>
class ItemStorage
{
public:
    explicit ItemStorage(std::string_view name)
        : m_name{ name }
    {
        if (m_name.empty())
        {
            throw InvalidItemError("ItemStorage: имя склада не может быть пустым.");
        }
    }

    // Обычные методы: всё, что им нужно, задано параметром класса T
    void Add(std::unique_ptr<T> item)
    {
        if (!item)
        {
            throw InvalidItemError("ItemStorage «" + m_name + "»: нельзя добавить пустой предмет.");
        }
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const noexcept
    {
        return m_items.size();
    }

    [[nodiscard]] bool IsEmpty() const noexcept
    {
        return m_items.empty();
    }

    [[nodiscard]] std::string_view GetName() const noexcept
    {
        return m_name;
    }

    // Тип элемента известен точно: для ItemStorage<Weapon> возвращается Weapon&
    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    const T& operator[](std::size_t index) const
    {
        return *m_items.at(index);
    }

    [[nodiscard]] std::size_t CountEquipped() const
    {
        const auto equipped = std::ranges::count_if(m_items, [](const auto& item) { return item->IsEquipped(); });
        return static_cast<std::size_t>(equipped);
    }

    [[nodiscard]] std::size_t CountAvailable() const
    {
        return m_items.size() - CountEquipped();
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        std::vector<std::unique_ptr<T>> released{};
        released.swap(m_items);
        return released;
    }

    // Шаблонный метод: свой параметр U, помимо параметра класса T.
    // Принять можно только склад более частного типа: U — наследник T.
    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(ItemStorage<U>& other)
    {
        // std::ranges::move переносит unique_ptr из освобождённого склада в конец этого
        std::ranges::move(other.ReleaseAll(), std::back_inserter(m_items));
    }

private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_items{};
};

} // namespace rpg
