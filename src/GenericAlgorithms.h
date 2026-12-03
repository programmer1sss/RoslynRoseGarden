#pragma once

#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include "Money.h"

namespace generic_algo {

// ============================================================================
// Базовий шаблон для отримання текстового опису об'єкта довільного типу T
// ============================================================================
template <typename T>
struct ItemDescriber {
    static std::string describe(const T& item) {
        return item.describe();
    }
};

// ============================================================================
// ПОВНА СПЕЦІАЛІЗАЦІЯ для типу Money
// Тип Money не має методу describe(), тому спеціалізація адаптує його вивід
// ============================================================================
template <>
struct ItemDescriber<Money> {
    static std::string describe(const Money& m) {
        std::ostringstream oss;
        oss << m << " грн";
        return oss.str();
    }
};

// ============================================================================
// ЧАСТКОВА СПЕЦІАЛІЗАЦІЯ для розумних вказівників std::unique_ptr<T>
// Безпечно перевіряє на nullptr та делегує опис базовому типу T
// ============================================================================
template <typename T>
struct ItemDescriber<std::unique_ptr<T>> {
    static std::string describe(const std::unique_ptr<T>& ptr) {
        if (!ptr) {
            return "<nullptr>";
        }
        return ItemDescriber<T>::describe(*ptr);
    }
};

// Функція-обгортка, що автоматично обирає потрібну спеціалізацію ItemDescriber<T>
template <typename T>
std::string describeItem(const T& item) {
    return ItemDescriber<T>::describe(item);
}

// 1. Обчислення суми довільної числової/вартісної характеристики по діапазону
template <typename InputIt, typename T, typename Projection>
T sumBy(InputIt first, InputIt last, T init, Projection proj) {
    for (; first != last; ++first) {
        init = std::move(init) + proj(*first);
    }
    return init;
}

// 2. Пошук елемента з максимальним ключем за довільною проєкцією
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

// 4. Форматований вивід діапазону у потік із користувацьким форматувальником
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

// Перевантаження printRange без форматувальника — використовує спеціалізації ItemDescriber<T>
template <typename InputIt>
void printRange(std::ostream& os,
                InputIt first,
                InputIt last,
                const char* separator = "\n",
                const char* prefix = "  ") {
    printRange(os, first, last,
        [](const auto& elem) {
            using ElemType = std::decay_t<decltype(elem)>;
            return ItemDescriber<ElemType>::describe(elem);
        },
        separator, prefix);
}

// 5. Обмеження значення в межах [minVal, maxVal]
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