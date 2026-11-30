#include "PottedPlant.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

PottedPlant::PottedPlant(std::string varietyCode,
                         std::string plantName,
                         double potVolumeLiters,
                         Money basePrice,
                         std::string bloomingPeriod,
                         bool frostHardy)
    : varietyCode_(std::move(varietyCode)),
      plantName_(std::move(plantName)),
      potVolumeLiters_(potVolumeLiters),
      basePrice_(basePrice),
      bloomingPeriod_(std::move(bloomingPeriod)),
      frostHardy_(frostHardy)
{
    if (varietyCode_.empty() || plantName_.empty() || bloomingPeriod_.empty()) {
        throw std::invalid_argument("PottedPlant: empty string field");
    }
    if (potVolumeLiters_ <= 0.0 || basePrice_.totalCents() < 0) {
        throw std::invalid_argument("PottedPlant: invalid pot volume or price");
    }
}

Money PottedPlant::unitPrice() const {
    long long cents = basePrice_.totalCents();
    // Надбавка 15.00 грн за кожен літр об'єму горщика понад 2 л
    if (potVolumeLiters_ > 2.0) {
        long long extraLiters = static_cast<long long>(potVolumeLiters_ - 2.0);
        cents += extraLiters * 1500;
    }
    return Money(cents / 100, static_cast<int>(cents % 100));
}

int PottedPlant::recommendedSeasonCode() const {
    // Морозостійкі рослини висаджують навесні (1), теплолюбні — влітку (2)
    return frostHardy_ ? static_cast<int>(PlantingSeason::Spring)
                       : static_cast<int>(PlantingSeason::Summer);
}

std::string PottedPlant::describe() const {
    std::ostringstream oss;
    oss << "[POTTED] " << varietyCode_ << " \"" << plantName_ << "\""
        << " | горщик: " << potVolumeLiters_ << " л"
        << " | цвітіння: " << bloomingPeriod_
        << (frostHardy_ ? " (морозостійка)" : " (теплолюбна)")
        << " | сезон висадки: " << seasonToString(recommendedSeasonCode())
        << " | ціна: " << unitPrice() << " грн";
    return oss.str();
}

void PottedPlant::saveRecord(std::ostream& os) const {
    os << "POTTED "
       << varietyCode_ << ' '
       << std::quoted(plantName_) << ' '
       << potVolumeLiters_ << ' '
       << basePrice_ << ' '
       << std::quoted(bloomingPeriod_) << ' '
       << (frostHardy_ ? 1 : 0);
}

PottedPlant* PottedPlant::clone() const {
    return new PottedPlant(*this);
}