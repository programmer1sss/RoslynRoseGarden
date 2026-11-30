#include <iostream>
#include <sstream>
#include <memory>
#include "PlantingMaterial.h"
#include "TreeSeedling.h"
#include "PottedPlant.h"
#include "Nursery.h"
#include "NurseryOrder.h"
#include "DiamondExperiment.h"

int main() {

    // ── (а) Абстрактний базовий клас PlantingMaterial і віртуальний деструктор ──
    std::cout << "=== (а) Абстрактний інтерфейс PlantingMaterial ===\n";
    // PlantingMaterial rawItem; // ПОМИЛКА КОМПІЛЯЦІЇ: cannot declare variable of abstract type
    {
        std::unique_ptr<PlantingMaterial> polyPtr = std::make_unique<TreeSeedling>(
            "CHERRY-01", "Вишня Чорнокорка", 2, 130, Money(150, 0), "Магалебка", false);

        // Робота виключно через const-інтерфейс абстрактного базового класу:
        const PlantingMaterial& iface = *polyPtr;
        std::cout << "  Текстовий опис (describe):        " << iface.describe() << '\n'
                  << "  Число 1 — ціна одиниці:           " << iface.unitPrice() << " грн\n"
                  << "  Число 2 — код сезону висадки:     " << iface.recommendedSeasonCode()
                  << " (" << seasonToString(iface.recommendedSeasonCode()) << ")\n";

        // При виході з блоку спрацьовує віртуальний деструктор ~PlantingMaterial()
    }
    std::cout << "  Об'єкт коректно знищено через вказівник на абстрактну базу.\n\n";






    // ── (б) Дві конкретні реалізації з відчутно різною поведінкою ──
    std::cout << "=== (б) Порівняння поведінки TreeSeedling та PottedPlant ===\n";
   
    // 1) Открытая корневая система (bareRoot = true), высота 145 см -> базовая цена 140 грн, сезон Осень.
    TreeSeedling bareApple("APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true);

    std::string info = bareApple.describe();
std::cout << info << '\n';

    // 2) Закрытая корневая система (bareRoot = false), высота 175 см (> 160 см) ->
    //    к цене 160 грн добавляется +25% за контейнер (200 грн) и +30 грн за высоту = 230 грн, сезон Весна.
    TreeSeedling containerPear("PEAR-ZKS", "Груша Конференція", 3, 175, Money(160, 0), "Айва А", false);

    // Создаем два горшковых растения с разным объемом горшка и морозостойкостью:
    // 1) Горшок 4 л (> 2 л -> надбавка 2 * 15 = 30 грн -> 240 грн), морозостойкая -> сезон Весна.
    PottedPlant hardyHydrangea("HYDR-01", "Гортензія волотиста", 4.0, Money(210, 0), "липень–вересень", true);

    // 2) Горшок 3 л (> 2 л -> надбавка 1 * 15 = 15 грн -> 200 грн), теплолюбивая -> сезон Лето.
    PottedPlant tropicalBougainvillea("BOUG-02", "Бугенвілія", 3.0, Money(185, 0), "травень–жовтень", false);

    std::cout << "  [Саджанець ВКС]  ціна = " << bareApple.unitPrice()
              << " грн, сезон = " << seasonToString(bareApple.recommendedSeasonCode()) << '\n';
    std::cout << "  [Саджанець ЗКС]  ціна = " << containerPear.unitPrice()
              << " грн (надбавка за ЗКС + висоту >160 см), сезон = "
              << seasonToString(containerPear.recommendedSeasonCode()) << '\n';
    std::cout << "  [Горщикова мор.] ціна = " << hardyHydrangea.unitPrice()
              << " грн (надбавка за горщик 4 л), сезон = "
              << seasonToString(hardyHydrangea.recommendedSeasonCode()) << '\n';
    std::cout << "  [Горщикова теп.] ціна = " << tropicalBougainvillea.unitPrice()
              << " грн (надбавка за горщик 3 л), сезон = "
              << seasonToString(tropicalBougainvillea.recommendedSeasonCode()) << "\n\n";

    // ── (в) Клас-колекція Nursery на std::vector<std::unique_ptr<PlantingMaterial>> ──
    std::cout << "=== (в) Формування колекції Nursery (володіння через unique_ptr) ===\n";
    Nursery catalog;
    catalog.add(std::make_unique<TreeSeedling>(bareApple));
    catalog.add(std::make_unique<TreeSeedling>(containerPear));
    catalog.add(std::make_unique<PottedPlant>(hardyHydrangea));
    catalog.add(std::make_unique<PottedPlant>(tropicalBougainvillea));
    std::cout << "  Додано позицій у каталог: " << catalog.size() << "\n\n";

    // ── (г) Три поліморфні операції над колекцією (без згадки конкретних класів) ──
    std::cout << "=== (г.1) Поліморфне виведення каталогу (printAll) ===\n";
    catalog.printAll(std::cout);

    std::cout << "\n=== (г.2) Поліморфне підсумовування цін (totalCatalogValue) ===\n";
    std::cout << "  Загальна вартість усіх саджанців у каталозі: "
              << catalog.totalCatalogValue() << " грн\n";

    std::cout << "\n=== (г.3) Поліморфна фільтрація за предикатом (filter) ===\n";
    // Фільтр 1: усі рослини, рекомендовані для весняної висадки (код 1)
    Nursery springPlants = catalog.filter([](const PlantingMaterial& item) {
        return item.recommendedSeasonCode() == static_cast<int>(PlantingSeason::Spring);
    });
    std::cout << "  Добірка 1 — рекомендований сезон 'Весна' (" << springPlants.size() << " шт.):\n";
    springPlants.printAll(std::cout);
    std::cout << "  Сума весняної добірки: " << springPlants.totalCatalogValue() << " грн\n\n";

    // Фільтр 2: рослини вартістю від 200 грн
    Nursery premiumPlants = catalog.filter([](const PlantingMaterial& item) {
        return item.unitPrice() >= Money(200, 0);
    });
    std::cout << "  Добірка 2 — позиції дорожчі за 200.00 грн (" << premiumPlants.size() << " шт.):\n";
    premiumPlants.printAll(std::cout);

    // ── (д) Коваріантний метод clone() та глибоке копіювання колекції ──
    std::cout << "\n=== (д) Демонстрація коваріантного clone() ===\n";
    // Прямий виклик clone() на конкретному типі повертає саме TreeSeedling* (коваріантність):
    std::unique_ptr<TreeSeedling> treeCopy(bareApple.clone());
    std::cout << "  Коваріантний клон дерева (підщепа '" << treeCopy->getRootstock() << "'):\n"
              << "    " << treeCopy->describe() << '\n';

    // Поліморфне копіювання всієї колекції Nursery через clone()
    Nursery catalogBackup = catalog;
    std::cout << "  Глибока копія каталогу створена: " << catalogBackup.size() << " позицій.\n"
              << "  Адреса елемента [0] в оригіналі: " << &catalog.at(0) << '\n'
              << "  Адреса елемента [0] у копії:     " << &catalogBackup.at(0)
              << " (незалежні об'єкти)\n\n";

    // ── Додатково: серіалізація та композиція (NurseryOrder) ──
    std::cout << "=== Додатково: Композиція NurseryOrder та серіалізація ===\n";
    std::stringstream buffer;
    catalog.save(buffer);
    Nursery loadedCatalog;
    loadedCatalog.load(buffer);
    std::cout << "  Збережено та відновлено з потоку: " << loadedCatalog.size()
              << " позицій, сума = " << loadedCatalog.totalCatalogValue() << " грн\n";

    NurseryOrder order("Олена Коваленко", 10);
    order.addPlant(std::unique_ptr<PlantingMaterial>(bareApple.clone()));
    order.addPlant(std::unique_ptr<PlantingMaterial>(hardyHydrangea.clone()));
    std::cout << "  Замовлення клієнта '" << order.getCustomerName()
              << "' зі знижкою " << order.getDiscountPercent() << "%: "
              << order.calculateTotalWithDiscount() << " грн\n";

    runDiamondExperiment(std::cout);

    return 0;
}