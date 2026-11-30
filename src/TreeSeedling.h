#pragma once

#include <string>
#include "PlantingMaterial.h"

class TreeSeedling : public PlantingMaterial {
public:
    TreeSeedling(std::string varietyCode,
                 std::string speciesName,
                 int ageYears,
                 int heightCm,
                 Money basePrice,
                 std::string rootstock,
                 bool bareRoot);

    const std::string& getVarietyCode() const { return varietyCode_; }
    const std::string& getSpeciesName() const { return speciesName_; }
    int getAgeYears() const                   { return ageYears_; }
    int getHeightCm() const                   { return heightCm_; }
    const std::string& getRootstock() const   { return rootstock_; }
    bool isBareRoot() const                   { return bareRoot_; }

    double expectedYieldKg() const;

    std::string describe() const override;
    Money unitPrice() const override;
    int recommendedSeasonCode() const override;
    void saveRecord(std::ostream& os) const override;

    // Коваріантний тип повернення
    TreeSeedling* clone() const override;

private:
    std::string varietyCode_;
    std::string speciesName_;
    int ageYears_ = 1;
    int heightCm_ = 0;
    Money basePrice_{0, 0};
    std::string rootstock_;
    bool bareRoot_ = true; // true — відкрита коренева система (ВКС), false — закрита (ЗКС)
};