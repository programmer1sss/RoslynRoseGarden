#pragma once

#include <string>
#include <iostream>
#include "Money.h"

enum class PlantingSeason : int {
    Spring = 1, // Весна
    Summer = 2, // Літо
    Autumn = 3, // Осінь
    Winter = 4  // Зима
};

class PlantingMaterial {
public:
    virtual ~PlantingMaterial() = default;

    // 1. Текстовий опис
    virtual std::string describe() const = 0;

    // 2. Дві числові характеристики: ціна одиниці та код рекомендованого сезону висадки
    virtual Money unitPrice() const = 0;
    virtual int recommendedSeasonCode() const = 0;

    // Серіалізація запису
    virtual void saveRecord(std::ostream& os) const = 0;

    // Коваріантний метод клонування
    virtual PlantingMaterial* clone() const = 0;
};

std::string seasonToString(int seasonCode);
std::ostream& operator<<(std::ostream& os, const PlantingMaterial& item);