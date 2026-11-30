#include "Nursery.h"
#include "TreeSeedling.h"
#include "PottedPlant.h"
#include <iomanip>
#include <stdexcept>

Nursery::Nursery(const Nursery& other) {
    items_.reserve(other.items_.size());
    for (const auto& item : other.items_) {
        items_.emplace_back(item->clone());
    }
}

Nursery& Nursery::operator=(const Nursery& other) {
    if (this != &other) {
        Nursery temp(other);
        items_ = std::move(temp.items_);
    }
    return *this;
}

void Nursery::add(std::unique_ptr<PlantingMaterial> item) {
    if (!item) {
        throw std::invalid_argument("Nursery::add: null pointer");
    }
    items_.push_back(std::move(item));
}

void Nursery::printAll(std::ostream& os) const {
    for (const auto& item : items_) {
        os << "  " << item->describe() << '\n';
    }
}

Money Nursery::totalCatalogValue() const {
    Money total(0, 0);
    for (const auto& item : items_) {
        total += item->unitPrice();
    }
    return total;
}

Nursery Nursery::filter(const std::function<bool(const PlantingMaterial&)>& predicate) const {
    Nursery result;
    for (const auto& item : items_) {
        if (predicate(*item)) {
            result.add(std::unique_ptr<PlantingMaterial>(item->clone()));
        }
    }
    return result;
}

void Nursery::save(std::ostream& os) const {
    for (const auto& item : items_) {
        item->saveRecord(os);
        os << '\n';
    }
}

void Nursery::load(std::istream& is) {
    items_.clear();
    std::string type;

    while (is >> type) {
        if (type == "TREE") {
            std::string code, name, rootstock;
            int age = 0, height = 0, bareFlag = 0;
            Money basePrice;
            if (!(is >> code >> std::quoted(name) >> age >> height >> basePrice >> std::quoted(rootstock) >> bareFlag)) {
                is.setstate(std::ios::failbit);
                return;
            }
            items_.push_back(std::make_unique<TreeSeedling>(
                code, name, age, height, basePrice, rootstock, bareFlag != 0));
        } else if (type == "POTTED") {
            std::string code, name, period;
            double volume = 0.0;
            int hardyFlag = 0;
            Money basePrice;
            if (!(is >> code >> std::quoted(name) >> volume >> basePrice >> std::quoted(period) >> hardyFlag)) {
                is.setstate(std::ios::failbit);
                return;
            }
            items_.push_back(std::make_unique<PottedPlant>(
                code, name, volume, basePrice, period, hardyFlag != 0));
        } else {
            is.setstate(std::ios::failbit);
            return;
        }
    }
}