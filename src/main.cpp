#include <iostream>
#include <sstream>
#include <memory>
#include <numeric>
#include "PlantingMaterial.h"
#include "TreeSeedling.h"
#include "PottedPlant.h"
#include "Nursery.h"
#include "NurseryOrder.h"
#include "DiamondExperiment.h"
#include "NurseryBuffer.h"
#include "GenericAlgorithms.h"

void demonstrateNurseryBufferAndAlgorithms() {
    using namespace generic_algo;

    std::cout << "\n=== (е) Шаблон контейнера NurseryBuffer<T> та шаблонні алгоритми ===\n";

    // =========================================================================
    // ТИП 1: std::unique_ptr<PlantingMaterial> (некопійований поліморфний тип)
    // =========================================================================
    std::cout << "\n  --- Інстанціювання 1: std::unique_ptr<PlantingMaterial> ---\n";
    NurseryBuffer<std::unique_ptr<PlantingMaterial>> shelf;
    shelf.reserve(4); // Перевірка розділення size та capacity
    std::cout << "  Після reserve(4): size = " << shelf.size()
              << ", capacity = " << shelf.capacity() << '\n';

    shelf.push_back(std::make_unique<TreeSeedling>(
        "APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true));
    shelf.push_back(std::make_unique<TreeSeedling>(
        "PEAR-ZKS", "Груша Конференція", 3, 175, Money(160, 0), "Айва А", false));
    shelf.push_back(std::make_unique<PottedPlant>(
        "HYDR-01", "Гортензія волотиста", 4.0, Money(210, 0), "липень–вересень", true));
    shelf.push_back(std::make_unique<PottedPlant>(
        "BOUG-02", "Бугенвілія", 3.0, Money(185, 0), "травень–жовтень", false));

    std::cout << "  Після додавання 4 елементів: size = " << shelf.size()
              << ", capacity = " << shelf.capacity() << '\n';

    // Додавання 5-го елемента викликає автоматичне розширення місткості (reallocate)
    shelf.push_back(std::make_unique<TreeSeedling>(
        "CHERRY-01", "Вишня Чорнокорка", 2, 130, Money(150, 0), "Магалебка", false));
    std::cout << "  Після додавання 5-го елемента: size = " << shelf.size()
              << ", capacity = " << shelf.capacity() << '\n';

    shelf.pop_back();
    shelf.shrink_to_fit();
    std::cout << "  Після pop_back() та shrink_to_fit(): size = " << shelf.size()
              << ", capacity = " << shelf.capacity() << "\n\n";

    std::cout << "  [1] printRange (unique_ptr<PlantingMaterial>):\n";
    printRange(std::cout, shelf.begin(), shelf.end(),
        [](const auto& ptr) { return ptr->describe(); }, "\n", "    * ");

    Money total = sumBy(shelf.begin(), shelf.end(), Money(0, 0),
        [](const auto& ptr) { return ptr->unitPrice(); });
    std::cout << "  [2] sumBy — загальна вартість: " << total << " грн\n";

    auto maxIt = maxElementBy(shelf.begin(), shelf.end(),
        [](const auto& ptr) { return ptr->unitPrice(); });
    if (maxIt != shelf.end()) {
        std::cout << "  [3] maxElementBy — найдорожча позиція: "
                  << (*maxIt)->unitPrice() << " грн\n";
    }

    std::size_t springCount = countMatching(shelf.begin(), shelf.end(),
        [](const auto& ptr) {
            return ptr->recommendedSeasonCode() == static_cast<int>(PlantingSeason::Spring);
        });
    std::cout << "  [4] countMatching — рекомендовано на весну: " << springCount << " шт.\n";

    int safeDiscount = clampValue(75, 0, 50);
    std::cout << "  [5] clampValue(75, 0, 50) — обмежена знижка: " << safeDiscount << "%\n";

    auto foundDesc = findFirstMapped(
        shelf.begin(), shelf.end(),
        [](const auto& ptr) { return ptr->unitPrice() > Money(235, 0); },
        [](const auto& ptr) { return ptr->describe(); }
    );
    std::cout << "  [6] findFirstMapped (> 235 грн): "
              << (foundDesc ? *foundDesc : "не знайдено") << '\n';

    // =========================================================================
    // ТИП 2: Money (грошовий тип-значення + перевірка Правила п'яти)
    // =========================================================================
    std::cout << "\n  --- Інстанціювання 2: Money ---\n";
    NurseryBuffer<Money> priceList;
    priceList.emplace_back(140, 0);
    priceList.emplace_back(230, 0);
    priceList.emplace_back(240, 0);

    NurseryBuffer<Money> copiedPrices = priceList;             // Конструктор копіювання
    NurseryBuffer<Money> movedPrices  = std::move(priceList);  // Переміщувальний конструктор

    Money stlSum = std::accumulate(movedPrices.begin(), movedPrices.end(), Money(0, 0));
    std::cout << "  Правило п'яти (Money): size оригіналу після move = " << priceList.size()
              << ", size копії = " << copiedPrices.size()
              << ", std::accumulate = " << stlSum << " грн\n";

    std::cout << "  [1] printRange (Money): ";
    printRange(std::cout, movedPrices.begin(), movedPrices.end(),
        [](const Money& m) {
            std::ostringstream oss;
            oss << m << " грн";
            return oss.str();
        }, ", ", "");

    Money moneySum = sumBy(movedPrices.begin(), movedPrices.end(), Money(0, 0),
        [](const Money& m) { return m; });
    std::cout << "  [2] sumBy (Money): " << moneySum << " грн\n";

    auto maxPriceIt = maxElementBy(movedPrices.begin(), movedPrices.end(),
        [](const Money& m) { return m; });
    if (maxPriceIt != movedPrices.end()) {
        std::cout << "  [3] maxElementBy (Money): " << *maxPriceIt << " грн\n";
    }

    std::size_t expensiveCount = countMatching(movedPrices.begin(), movedPrices.end(),
        [](const Money& m) { return m >= Money(200, 0); });
    std::cout << "  [4] countMatching (>= 200 грн): " << expensiveCount << " шт.\n";

    Money clampedMoney = clampValue(Money(320, 0), Money(100, 0), Money(250, 0));
    std::cout << "  [5] clampValue (Money): " << clampedMoney << " грн\n";

    auto foundPriceCents = findFirstMapped(
        movedPrices.begin(), movedPrices.end(),
        [](const Money& m) { return m > Money(200, 0); },
        [](const Money& m) { return m.totalCents(); }
    );
    std::cout << "  [6] findFirstMapped (> 200 грн, у копійках): "
              << (foundPriceCents ? std::to_string(*foundPriceCents) : "не знайдено") << '\n';

    // =========================================================================
    // ТИП 3: TreeSeedling (основний конкретний клас варіанта за значенням)
    // =========================================================================
    std::cout << "\n  --- Інстанціювання 3: TreeSeedling (основний клас варіанта) ---\n";
    NurseryBuffer<TreeSeedling> seedlingLot;
    seedlingLot.emplace_back("APPLE-01", "Яблуня Ренет Симиренка", 2, 140, Money(135, 0), "М9", true);
    seedlingLot.emplace_back("PEAR-02", "Груша Ноябрська", 3, 180, Money(170, 0), "Айва А", false);
    seedlingLot.emplace_back("PLUM-03", "Слива Стенлей", 1, 115, Money(120, 0), "Алича", true);

    std::cout << "  [1] printRange (TreeSeedling):\n";
    printRange(std::cout, seedlingLot.begin(), seedlingLot.end(),
        [](const TreeSeedling& s) { return s.describe(); }, "\n", "    * ");

    Money lotTotal = sumBy(seedlingLot.begin(), seedlingLot.end(), Money(0, 0),
        [](const TreeSeedling& s) { return s.unitPrice(); });
    std::cout << "  [2] sumBy (TreeSeedling): " << lotTotal << " грн\n";

    auto tallestIt = maxElementBy(seedlingLot.begin(), seedlingLot.end(),
        [](const TreeSeedling& s) { return s.getHeightCm(); });
    if (tallestIt != seedlingLot.end()) {
        std::cout << "  [3] maxElementBy (найвищий саджанець): "
                  << tallestIt->getSpeciesName() << " (" << tallestIt->getHeightCm() << " см)\n";
    }

    std::size_t bareRootCount = countMatching(seedlingLot.begin(), seedlingLot.end(),
        [](const TreeSeedling& s) { return s.isBareRoot(); });
    std::cout << "  [4] countMatching (ВКС): " << bareRootCount << " шт.\n";

    int clampedHeight = clampValue(seedlingLot[1].getHeightCm(), 120, 160);
    std::cout << "  [5] clampValue (висота саджанця в межах [120, 160]): " << clampedHeight << " см\n";

    auto foundApple = findFirstMapped(
        seedlingLot.begin(), seedlingLot.end(),
        [](const TreeSeedling& s) { return s.getRootstock() == "М9"; },
        [](const TreeSeedling& s) { return s.getSpeciesName(); }
    );
    std::cout << "  [6] findFirstMapped (підщепа М9): "
              << (foundApple ? *foundApple : "не знайдено") << '\n';
}

int main() {
    // ── (а) Абстрактний базовий клас PlantingMaterial і віртуальний деструктор ──
    std::cout << "=== (а) Абстрактний клас PlantingMaterial ===\n";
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

    // 1) Відкрита коренева система (bareRoot = true), висота 145 см -> базова ціна 140 грн, сезон Осінь.
    TreeSeedling bareApple("APPLE-M9", "Яблуня Голден Делішес", 2, 145, Money(140, 0), "М9", true);

    // 2) Закрита коренева система (bareRoot = false), висота 175 см (> 160 см) ->
    //    до ціни 160 грн додається +25% за контейнер (200 грн) та +30 грн за висоту = 230 грн, сезон Весна.
    TreeSeedling containerPear("PEAR-ZKS", "Груша Конференція", 3, 175, Money(160, 0), "Айва А", false);

    // Створюємо дві горщикові рослини з різним об'ємом горщика та морозостійкістю:
    // 1) Горщик 4 л (> 2 л -> надбавка 2 * 15 = 30 грн -> 240 грн), морозостійка -> сезон Весна.
    PottedPlant hardyHydrangea("HYDR-01", "Гортензія волотиста", 4.0, Money(210, 0), "липень–вересень", true);

    // 2) Горщик 3 л (> 2 л -> надбавка 1 * 15 = 15 грн -> 200 грн), теплолюбна -> сезон Літо.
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
    std::cout << "  Глибока копія каталогу створена: " << catalogBackup.size() << " позицій.\n";
    std::cout << "  Адреса елемента [0] в оригіналі: " << &catalog.at(0) << '\n';
    std::cout << "  Адреса елемента [0] у копії:     " << &catalogBackup.at(0) << " (незалежні об'єкти)\n\n";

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

    // ── Ромбоподібне успадкування ──
    runDiamondExperiment(std::cout);

    // ── Шаблонний контейнер та шаблонні функції ──
    demonstrateNurseryBufferAndAlgorithms();

    return 0;
}