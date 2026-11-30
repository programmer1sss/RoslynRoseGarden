#pragma once

#include <string>
#include "PlantingMaterial.h"

class PottedPlant : public PlantingMaterial {
public:
    PottedPlant(std::string varietyCode,
                std::string plantName,
                double potVolumeLiters,
                Money basePrice,
                std::string bloomingPeriod,
                bool frostHardy);

    const std::string& getVarietyCode() const    { return varietyCode_; }
    const std::string& getPlantName() const      { return plantName_; }
    double getPotVolumeLiters() const            { return potVolumeLiters_; }
    const std::string& getBloomingPeriod() const { return bloomingPeriod_; }
    bool isFrostHardy() const                    { return frostHardy_; }

    std::string describe() const override;
    Money unitPrice() const override;
    int recommendedSeasonCode() const override;
    void saveRecord(std::ostream& os) const override;

    // Коваріантний тип повернення
    PottedPlant* clone() const override;

private:
    std::string varietyCode_;
    std::string plantName_;
    double potVolumeLiters_ = 1.0;
    Money basePrice_{0, 0};
    std::string bloomingPeriod_;
    bool frostHardy_ = true;
};