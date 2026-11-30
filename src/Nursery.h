#pragma once

#include <vector>
#include <memory>
#include <iostream>
#include <functional>
#include "PlantingMaterial.h"

class Nursery {
public:
    Nursery() = default;

    // Глибоке копіювання через коваріантний clone()
    Nursery(const Nursery& other);
    Nursery& operator=(const Nursery& other);

    Nursery(Nursery&&) noexcept = default;
    Nursery& operator=(Nursery&&) noexcept = default;

    void add(std::unique_ptr<PlantingMaterial> item);

    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }

    const PlantingMaterial& at(std::size_t i) const { return *items_.at(i); }
    PlantingMaterial& at(std::size_t i)             { return *items_.at(i); }

    // ── Три поліморфні операції без згадки конкретних класів ──

    // 1. Виведення всіх елементів
    void printAll(std::ostream& os) const;

    // 2. Підсумовування числової характеристики (ціна одиниці)
    Money totalCatalogValue() const;

    // 3. Фільтрація за довільним предикатом
    Nursery filter(const std::function<bool(const PlantingMaterial&)>& predicate) const;

    void save(std::ostream& os) const;
    void load(std::istream& is);

private:
    std::vector<std::unique_ptr<PlantingMaterial>> items_;
};