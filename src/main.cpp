#include <iostream>
#include <fstream>
#include <memory>
#include "FruitSeedling.h"
#include "OrnamentalShrub.h"
#include "Nursery.h"
#include "NurseryOrder.h"
#include "DiamondExperiment.h"

int main()
{
    // ── (а) Базовий клас зі спільним станом, const-геттерами та віртуальним деструктором ──
    std::cout << "=== (а) Базовий клас PlantingMaterial: const-геттери та віртуальний деструктор ===\n";
    {
        std::unique_ptr<PlantingMaterial> basePtr = std::make_unique<FruitSeedling>(
            "CHERRY-01", "Вишня Чорнокорка", 2, 130, Money(150, 0), "Магалебка", false);

        const PlantingMaterial &baseRef = *basePtr; // доступ лише до const-інтерфейсу бази
        std::cout << "  Код сорту:    " << baseRef.getVarietyCode() << '\n'
                  << "  Назва:        " << baseRef.getName() << '\n'
                  << "  Вік / Висота: " << baseRef.getAgeYears() << " р. / "
                  << baseRef.getHeightCm() << " см\n"
                  << "  Базова ціна:  " << baseRef.getBasePrice() << " грн\n";

        basePtr.reset(); // поліморфне знищення похідного об'єкта через вказівник на базу
        std::cout << "  Об'єкт коректно знищено через вказівник на базовий клас.\n\n";
    }

    // ── (б) Похідні класи з власними полями та змістовними методами ──
    std::cout << "=== (б) Спеціалізовані похідні класи (FruitSeedling та OrnamentalShrub) ===\n";
    FruitSeedling apple("APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true);
    OrnamentalShrub hydrangea("HYDR-01", "Гортензія волотиста", 2, 115, Money(210, 0), "липень–вересень", "біло-рожевий");

    std::cout << "  [FruitSeedling] Підщепа: " << apple.getRootstock()
              << ", карликова: " << (apple.isDwarf() ? "так" : "ні")
              << ", прогноз врожаю: " << apple.expectedYieldKg() << " кг"
              << ", фінальна ціна: " << apple.calculateFinalPrice() << " грн\n";

    std::cout << "  [OrnamentalShrub] Цвітіння: " << hydrangea.getBloomingPeriod()
              << ", колір: " << hydrangea.getFlowerColor()
              << ", літнє: " << (hydrangea.isSummerBlooming() ? "так" : "ні")
              << ", фінальна ціна: " << hydrangea.calculateFinalPrice() << " грн\n\n";

    // ── (в) Клас-колекція на std::unique_ptr<PlantingMaterial> та поліморфна обробка ──
    std::cout << "=== (в) Колекція Nursery на std::unique_ptr та поліморфізм ===\n";
    Nursery nursery;
    nursery.add(std::make_unique<FruitSeedling>(
        "APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true));
    nursery.add(std::make_unique<FruitSeedling>(
        "PEAR-SEED", "Груша Конференція", 3, 190, Money(160, 0), "Сіянець груші", false));
    nursery.add(std::make_unique<OrnamentalShrub>(
        "HYDR-01", "Гортензія волотиста", 2, 115, Money(210, 0), "липень–вересень", "біло-рожевий"));
    nursery.add(std::make_unique<OrnamentalShrub>(
        "FORS-02", "Форзиція проміжна", 1, 80, Money(95, 50), "квітень–травень", "яскраво-жовтий"));

    std::cout << "  Усього позицій у каталозі: " << nursery.size()
              << " (плодових: " << nursery.countByCategory("FRUIT")
              << ", декоративних: " << nursery.countByCategory("SHRUB") << ")\n";
    for (std::size_t i = 0; i < nursery.size(); ++i)
    {
        std::cout << "    " << nursery.at(i) << '\n';
    }
    std::cout << "  Загальна вартість каталогу: " << nursery.totalCatalogValue() << " грн\n";

    // Перевірка поліморфного збереження та відновлення з файлу
    {
        std::ofstream out("nursery_poly.txt");
        nursery.save(out);
    }
    Nursery restored;
    {
        std::ifstream in("nursery_poly.txt");
        restored.load(in);
    }
    std::cout << "  Відновлено з файлу: " << restored.size()
              << " позицій, сума: " << restored.totalCatalogValue() << " грн\n\n";

    // ── (г) Композиція в класі NurseryOrder (відношення has-a) ──
    std::cout << "=== (г) Композиція в класі NurseryOrder ===\n";
    NurseryOrder order("Олена Коваленко", 10); // знижка 10%
    order.addPlant(std::make_unique<FruitSeedling>(
        "APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true));
    order.addPlant(std::make_unique<OrnamentalShrub>(
        "HYDR-01", "Гортензія волотиста", 2, 115, Money(210, 0), "липень–вересень", "біло-рожевий"));

    std::cout << "  Клієнт:          " << order.getCustomerName() << '\n'
              << "  Позицій у кошику: " << order.itemCount() << '\n'
              << "  Сума без знижки: " << order.calculateSubtotal() << " грн\n"
              << "  До сплати (-" << order.getDiscountPercent() << "%): "
              << order.calculateTotalWithDiscount() << " грн\n";

    // ── (д) Окремий експеримент із ромбоподібним та віртуальним успадкуванням ──
    runDiamondExperiment(std::cout);

    return 0;
}