#include <iostream>
#include <memory>
#include <numeric>
#include "NurseryBuffer.h"
#include "TreeSeedling.h"
#include "PottedPlant.h"

void demonstrateNurseryBuffer() {
    std::cout << "\n=== Демонстрація шаблону контейнера NurseryBuffer<T> ===\n";

    // 1. Зберігання поліморфних елементів через std::unique_ptr<PlantingMaterial>
    NurseryBuffer<std::unique_ptr<PlantingMaterial>> shelf;
    shelf.reserve(4); // capacity = 4, size = 0

    shelf.push_back(std::make_unique<TreeSeedling>(
        "APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true));
    shelf.push_back(std::make_unique<PottedPlant>(
        "HYDR-01", "Гортензія волотиста", 4.0, Money(210, 0), "липень–вересень", true));

    std::cout << "  Після додавання: size = " << shelf.size()
              << ", capacity = " << shelf.capacity() << '\n';

    // 2. Обхід через ітератори (range-based for)
    for (const auto& plantPtr : shelf) {
        std::cout << "    * " << plantPtr->describe() << '\n';
    }

    // 3. Зберігання значень Money + перевірка Правила п'яти та STL-алгоритмів
    NurseryBuffer<Money> prices;
    prices.emplace_back(140, 0);
    prices.emplace_back(240, 0);
    prices.emplace_back(200, 0);

    NurseryBuffer<Money> pricesCopy = prices;            // Конструктор копіювання
    NurseryBuffer<Money> pricesMoved = std::move(prices); // Переміщувальний конструктор

    Money sum = std::accumulate(pricesMoved.begin(), pricesMoved.end(), Money(0, 0));
    std::cout << "  Копія містить: " << pricesCopy.size() << " цін, "
              << "сума через STL std::accumulate: " << sum << " грн\n";
}