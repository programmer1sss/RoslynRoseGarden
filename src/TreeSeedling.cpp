#include "TreeSeedling.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

TreeSeedling::TreeSeedling(std::string varietyCode,
                           std::string speciesName,
                           int ageYears,
                           int heightCm,
                           Money basePrice,
                           std::string rootstock,
                           bool bareRoot)
    : varietyCode_(std::move(varietyCode)),
      speciesName_(std::move(speciesName)),
      ageYears_(ageYears),
      heightCm_(heightCm),
      basePrice_(basePrice),
      rootstock_(std::move(rootstock)),
      bareRoot_(bareRoot)
{
    if (varietyCode_.empty() || speciesName_.empty() || rootstock_.empty()) {
        throw std::invalid_argument("TreeSeedling: empty string field");
    }
    if (ageYears_ <= 0 || heightCm_ <= 0 || basePrice_.totalCents() < 0) {
        throw std::invalid_argument("TreeSeedling: invalid numeric parameters");
    }
}

double TreeSeedling::expectedYieldKg() const {
    double base = (ageYears_ >= 3) ? 22.0 : (ageYears_ == 2 ? 12.0 : 5.0);
    return bareRoot_ ? base : base * 1.1;
}

Money TreeSeedling::unitPrice() const {
    long long cents = basePrice_.totalCents();
    // Закрита коренева система (ЗКС) додає +25% до базової ціни
    if (!bareRoot_) {
        cents = (cents * 125) / 100;
    }
    // Надбавка 30.00 грн за саджанці вище 160 см
    if (heightCm_ > 160) {
        cents += 3000;
    }
    return Money(cents / 100, static_cast<int>(cents % 100));
}

int TreeSeedling::recommendedSeasonCode() const {
    // Саджанці з відкритим коренем (ВКС) висаджують восени (3), із закритим (ЗКС) — навесні (1)
    return bareRoot_ ? static_cast<int>(PlantingSeason::Autumn)
                     : static_cast<int>(PlantingSeason::Spring);
}

std::string TreeSeedling::describe() const {
    std::ostringstream oss;
    oss << "[TREE] " << varietyCode_ << " \"" << speciesName_ << "\""
        << " | вік: " << ageYears_ << " р., висота: " << heightCm_ << " см"
        << " | підщепа: " << rootstock_ << (bareRoot_ ? " (ВКС)" : " (ЗКС)")
        << " | сезон висадки: " << seasonToString(recommendedSeasonCode())
        << " | ціна: " << unitPrice() << " грн";
    return oss.str();
}

void TreeSeedling::saveRecord(std::ostream& os) const {
    os << "TREE "
       << varietyCode_ << ' '
       << std::quoted(speciesName_) << ' '
       << ageYears_ << ' '
       << heightCm_ << ' '
       << basePrice_ << ' '
       << std::quoted(rootstock_) << ' '
       << (bareRoot_ ? 1 : 0);
}

TreeSeedling* TreeSeedling::clone() const {
    return new TreeSeedling(*this);
}