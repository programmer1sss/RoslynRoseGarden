#include "PlantingMaterial.h"

std::string seasonToString(int seasonCode) {
    switch (seasonCode) {
        case 1: return "Весна";
        case 2: return "Літо";
        case 3: return "Осінь";
        case 4: return "Зима";
        default: return "Невідомий сезон";
    }
}

std::ostream& operator<<(std::ostream& os, const PlantingMaterial& item) {
    os << item.describe();
    return os;
}