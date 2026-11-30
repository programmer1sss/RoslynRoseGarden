#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <type_traits>
#include "TreeSeedling.h"
#include "PottedPlant.h"
#include "Nursery.h"
#include "NurseryOrder.h"

// 1. Перевірка абстрактності базового класу та наявності віртуального деструктора
TEST(PlantingMaterialInterfaceTest, IsAbstractWithVirtualDestructor) {
    EXPECT_TRUE(std::is_abstract<PlantingMaterial>::value);
    EXPECT_TRUE(std::has_virtual_destructor<PlantingMaterial>::value);
}

// 2. Перевірка розрахунку ціни та сезону висадки для саджанця дерева (TreeSeedling)
TEST(TreeSeedlingTest, CalculatesPriceAndSeasonCorrectly) {
    TreeSeedling bareApple("APPLE-1", "Яблуня Голден", 2, 140, Money(100, 0), "М9", true);
    EXPECT_EQ(bareApple.unitPrice(), Money(100, 0));
    EXPECT_EQ(bareApple.recommendedSeasonCode(), static_cast<int>(PlantingSeason::Autumn));

    TreeSeedling containerPear("PEAR-1", "Груша Конференція", 3, 180, Money(200, 0), "Айва", false);
    // 200 * 1.25 = 250 + 30 за висоту > 160 см = 280.00 грн
    EXPECT_EQ(containerPear.unitPrice(), Money(280, 0));
    EXPECT_EQ(containerPear.recommendedSeasonCode(), static_cast<int>(PlantingSeason::Spring));
}

// 3. Перевірка розрахунку ціни та сезону висадки для горщикової рослини (PottedPlant)
TEST(PottedPlantTest, CalculatesPriceAndSeasonCorrectly) {
    PottedPlant rose("ROSE-1", "Троянда чайно-гібридна", 2.0, Money(150, 0), "червень–вересень", true);
    EXPECT_EQ(rose.unitPrice(), Money(150, 0));
    EXPECT_EQ(rose.recommendedSeasonCode(), static_cast<int>(PlantingSeason::Spring));

    PottedPlant hibiscus("HIB-1", "Гібіскус кімнатний", 5.0, Money(120, 0), "травень–жовтень", false);
    // +3 л понад 2 л * 15 грн = +45 грн -> 165.00 грн
    EXPECT_EQ(hibiscus.unitPrice(), Money(165, 0));
    EXPECT_EQ(hibiscus.recommendedSeasonCode(), static_cast<int>(PlantingSeason::Summer));
}

// 4. Перевірка коваріантного методу clone()
TEST(PolymorphismTest, CovariantCloneReturnsExactDerivedType) {
    TreeSeedling tree("OAK-1", "Дуб звичайний", 2, 120, Money(180, 0), "Сіянець", true);
    std::unique_ptr<TreeSeedling> treeClone(tree.clone());
    ASSERT_NE(treeClone, nullptr);
    EXPECT_EQ(treeClone->unitPrice(), tree.unitPrice());
    EXPECT_EQ(treeClone->getRootstock(), "Сіянець");

    PottedPlant fern("FERN-1", "Нефролепіс", 3.0, Money(90, 0), "декоративно-листяна", false);
    std::unique_ptr<PottedPlant> fernClone(fern.clone());
    ASSERT_NE(fernClone, nullptr);
    EXPECT_EQ(fernClone->unitPrice(), fern.unitPrice());
    EXPECT_DOUBLE_EQ(fernClone->getPotVolumeLiters(), 3.0);
}

// 5. Поліморфне виведення та підсумовування числової характеристики
TEST(NurseryCollectionTest, PolymorphicPrintAndTotalValue) {
    Nursery nursery;
    nursery.add(std::make_unique<TreeSeedling>("T1", "Яблуня", 2, 130, Money(120, 0), "М9", true));
    nursery.add(std::make_unique<PottedPlant>("P1", "Гортензія", 4.0, Money(200, 0), "липень–серпень", true));

    // 120.00 + (200.00 + 30.00) = 350.00 грн
    EXPECT_EQ(nursery.totalCatalogValue(), Money(350, 0));

    std::ostringstream oss;
    nursery.printAll(oss);
    const std::string output = oss.str();
    EXPECT_NE(output.find("Яблуня"), std::string::npos);
    EXPECT_NE(output.find("Гортензія"), std::string::npos);
}

// 6. Поліморфна фільтрація за предикатом
TEST(NurseryCollectionTest, PolymorphicFilterByPredicate) {
    Nursery nursery;
    nursery.add(std::make_unique<TreeSeedling>("T1", "Яблуня", 2, 130, Money(120, 0), "М9", true));      // Осінь (3)
    nursery.add(std::make_unique<TreeSeedling>("T2", "Вишня", 2, 140, Money(140, 0), "Магалебка", false)); // Весна (1)
    nursery.add(std::make_unique<PottedPlant>("P1", "Лаванда", 2.0, Money(85, 0), "червень–липень", true)); // Весна (1)

    Nursery springPlants = nursery.filter([](const PlantingMaterial& p) {
        return p.recommendedSeasonCode() == static_cast<int>(PlantingSeason::Spring);
    });

    EXPECT_EQ(springPlants.size(), 2u);
    EXPECT_EQ(nursery.size(), 3u);
}

// 7. Глибоке копіювання колекції Nursery через clone()
TEST(NurseryCollectionTest, DeepCopyCreatesIndependentObjects) {
    Nursery original;
    original.add(std::make_unique<PottedPlant>("P1", "Фікус", 3.0, Money(100, 0), "вічнозелена", false));

    Nursery copy = original;
    ASSERT_EQ(copy.size(), 1u);
    EXPECT_EQ(copy.totalCatalogValue(), original.totalCatalogValue());
    EXPECT_NE(&copy.at(0), &original.at(0));
}

// 8. Поліморфна серіалізація та композиція у NurseryOrder
TEST(SerializationAndOrderTest, RoundTripAndOrderDiscount) {
    Nursery original;
    original.add(std::make_unique<TreeSeedling>("T1", "Слива Ренклод", 2, 150, Money(135, 50), "Алича", true));
    original.add(std::make_unique<PottedPlant>("P1", "Туя Смарагд", 5.0, Money(180, 0), "хвойна", true));

    std::stringstream ss;
    original.save(ss);

    Nursery restored;
    restored.load(ss);
    ASSERT_EQ(restored.size(), 2u);
    EXPECT_EQ(restored.totalCatalogValue(), original.totalCatalogValue());

    NurseryOrder order("Олена Коваленко", 10);
    order.addPlant(std::make_unique<TreeSeedling>("T1", "Слива Ренклод", 2, 150, Money(100, 0), "Алича", true));
    EXPECT_EQ(order.calculateTotalWithDiscount(), Money(90, 0));
}