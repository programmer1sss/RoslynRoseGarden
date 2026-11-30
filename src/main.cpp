#include <iostream>
#include <fstream>
#include <memory>
#include "TreeSeedling.h"
#include "PottedPlant.h"
#include "Nursery.h"
#include "NurseryOrder.h"
#include "DiamondExperiment.h"

int main() {
    // Перевірка абстрактності інтерфейсу PlantingMaterial:
    // PlantingMaterial item; // ПОМИЛКА КОМПІЛЯЦІЇ: cannot declare variable of abstract type

    // ── (а) та (б) Абстрактний інтерфейс PlantingMaterial і дві конкретні реалізації ──
    std::cout << "=== (а, б) Поліморфний каталог розсадника ===\n";
    Nursery catalog;
    catalog.add(std::make_unique<TreeSeedling>(
        "APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true));
    catalog.add(std::make_unique<TreeSeedling>(
        "PEAR-ZKS", "Груша Конференція", 3, 175, Money(160, 0), "Айва А", false));
    catalog.add(std::make_unique<PottedPlant>(
        "HYDR-01", "Гортензія волотиста", 4.0, Money(210, 0), "липень–вересень", true));
    catalog.add(std::make_unique<PottedPlant>(
        "BOUG-02", "Бугенвілія", 3.0, Money(185, 0), "травень–жовтень", false));

    // ── (г.1) Поліморфне виведення ──
    catalog.printAll(std::cout);

    // ── (г.2) Поліморфне підсумовування числової характеристики (ціна одиниці) ──
    std::cout << "Загальна вартість каталогу: " << catalog.totalCatalogValue() << " грн\n\n";

    // ── (г.3) Поліморфна фільтрація за предикатом (рослини для весняної висадки) ──
    std::cout << "=== (г) Фільтрація за предикатом: рекомендований сезон — Весна ===\n";
    Nursery springSelection = catalog.filter([](const PlantingMaterial& item) {
        return item.recommendedSeasonCode() == static_cast<int>(PlantingSeason::Spring);
    });
    springSelection.printAll(std::cout);
    std::cout << "Вартість весняної добірки: " << springSelection.totalCatalogValue() << " грн\n\n";

    // ── (д) Демонстрація коваріантного clone() ──
    std::cout << "=== (д) Коваріантний clone() ===\n";
    TreeSeedling originalTree("CHERRY-01", "Вишня Чорнокорка", 2, 130, Money(150, 0), "Магалебка", false);
    std::unique_ptr<TreeSeedling> clonedTree(originalTree.clone()); // повертає саме TreeSeedling*
    std::cout << "  Оригінал: " << originalTree.describe() << '\n'
              << "  Клон:     " << clonedTree->describe() << "\n\n";

    // ── Композиція (NurseryOrder) ──
    std::cout << "=== Композиція: Замовлення клієнта ===\n";
    NurseryOrder order("Олена Коваленко", 10);
    order.addPlant(std::make_unique<TreeSeedling>(
        "APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true));
    order.addPlant(std::make_unique<PottedPlant>(
        "HYDR-01", "Гортензія волотиста", 4.0, Money(210, 0), "липень–вересень", true));

    std::cout << "  Клієнт:          " << order.getCustomerName() << '\n'
              << "  Сума без знижки: " << order.calculateSubtotal() << " грн\n"
              << "  До сплати (-" << order.getDiscountPercent() << "%): "
              << order.calculateTotalWithDiscount() << " грн\n";

    // ── Експеримент із ромбом ──
    runDiamondExperiment(std::cout);

    return 0;
}