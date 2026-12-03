#pragma once

#include <cstddef>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <utility>

namespace generic_algo {

// 1. Обчислення суми довільної числової/вартісної характеристики по діапазону
// Працює як зі значеннями, так і з розумними/звичайними вказівниками через проєкцію proj.
template <typename InputIt, typename T, typename Projection>
T sumBy(InputIt first, InputIt last, T init, Projection proj) {
    for (; first != last; ++first) {
        init = std::move(init) + proj(*first);
    }
    return init;
}

// 2. Пошук елемента з максимальним ключем за довільною проєкцією
// Повертає ітератор на знайдений елемент (або last, якщо діапазон порожній).
template <typename ForwardIt, typename KeyExtractor>
ForwardIt maxElementBy(ForwardIt first, ForwardIt last, KeyExtractor keyFn) {
    if (first == last) {
        return last;
    }

    ForwardIt bestIt = first;
    auto bestKey = keyFn(*bestIt);

    for (++first; first != last; ++first) {
        auto currentKey = keyFn(*first);
        if (bestKey < currentKey) {
            bestKey = std::move(currentKey);
            bestIt = first;
        }
    }
    return bestIt;
}

// 3. Підрахунок кількості елементів, що задовольняють довільний предикат
template <typename InputIt, typename Predicate>
std::size_t countMatching(InputIt first, InputIt last, Predicate pred) {
    std::size_t count = 0;
    for (; first != last; ++first) {
        if (pred(*first)) {
            ++count;
        }
    }
    return count;
}

// 4. Форматований вивід діапазону у потік із налаштовуваним перетворювачем та роздільником
template <typename InputIt, typename Formatter>
void printRange(std::ostream& os,
                InputIt first,
                InputIt last,
                Formatter fmt,
                const char* separator = "\n",
                const char* prefix = "  ") {
    bool isFirst = true;
    for (; first != last; ++first) {
        if (!isFirst) {
            os << separator;
        }
        os << prefix << fmt(*first);
        isFirst = false;
    }
    if (!isFirst) {
        os << '\n';
    }
}

// 5. Обмеження значення в межах [minVal, maxVal] (аналог std::clamp з перевіркою меж)
template <typename T>
const T& clampValue(const T& value, const T& minVal, const T& maxVal) {
    if (maxVal < minVal) {
        throw std::invalid_argument("clampValue: maxVal cannot be less than minVal");
    }
    if (value < minVal) {
        return minVal;
    }
    if (maxVal < value) {
        return maxVal;
    }
    return value;
}

// 6. Пошук першого елемента за предикатом із безпечним поверненням через std::optional
template <typename InputIt, typename Predicate, typename Mapper>
auto findFirstMapped(InputIt first, InputIt last, Predicate pred, Mapper mapFn)
    -> std::optional<decltype(mapFn(*first))> {
    for (; first != last; ++first) {
        if (pred(*first)) {
            return mapFn(*first);
        }
    }
    return std::nullopt;
}

} // namespace generic_algo