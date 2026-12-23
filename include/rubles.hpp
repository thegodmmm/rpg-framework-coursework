//
// ФАЙЛ rubles.hpp
//
#pragma once

#include <compare>
#include <iosfwd>

namespace rpg
{

// Денежная сумма для штрафов и залогов: хранит копейки, складывается и сравнивается как число.
class Rubles
{
public:
    constexpr Rubles() = default;

    // explicit запрещает неявное превращение числа в сумму: Rubles total = 10; не скомпилируется
    explicit constexpr Rubles(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * 100 + kopecks }
    {
    }

    [[nodiscard]] constexpr long long GetKopecks() const noexcept
    {
        return m_kopecks;
    }

    // Составное присваивание — метод: меняет левый объект и возвращает ссылку на него
    constexpr Rubles& operator+=(Rubles other) noexcept
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    constexpr Rubles& operator*=(int count) noexcept
    {
        m_kopecks *= static_cast<long long>(count);
        return *this;
    }

    // Бинарный + — свободная функция, выраженная через +=
    friend constexpr Rubles operator+(Rubles left, Rubles right) noexcept
    {
        left += right;
        return left;
    }

    friend constexpr Rubles operator*(Rubles price, int count) noexcept
    {
        price *= count;
        return price;
    }

    // Чтобы работало и 12 * fine
    friend constexpr Rubles operator*(int count, Rubles price) noexcept
    {
        price *= count;
        return price;
    }

    // C++20: = default сравнивает m_kopecks и даёт компилятору все шесть операторов сравнения
    auto operator<=>(const Rubles&) const = default;

    // Дружественная функция вывода: ей нужен доступ к закрытому m_kopecks
    friend std::ostream& operator<<(std::ostream& out, const Rubles& money);

private:
    long long m_kopecks{ 0 };
};

} // namespace rpg
