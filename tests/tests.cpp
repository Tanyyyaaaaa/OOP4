#include <gtest/gtest.h>
#include <memory>
#include "array.h"
#include "triangle.h"
#include "square.h"
#include "octagon.h"
#include "point.h"
#include "figure.h"

TEST(PointTest, ConstructionAndEquality) {
    Point<int> p1(1, 2);
    Point<int> p2(1, 2);
    Point<int> p3(3, 4);
    
    EXPECT_EQ(p1, p2);
    EXPECT_NE(p1, p3);
}

TEST(PointTest, DoublePoint) {
    Point<double> p1(1.5, 2.5);
    Point<double> p2(1.5, 2.5);
    
    EXPECT_EQ(p1, p2);
}

TEST(TriangleTest, AreaCalculation) {
    Triangle<double> triangle(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    EXPECT_NEAR(static_cast<double>(triangle), 0.5, 1e-9);
}

TEST(TriangleTest, GeometricCenter) {
    Triangle<double> triangle(
        Point<double>(0, 0),
        Point<double>(3, 0),
        Point<double>(0, 3)
    );
    
    Point<double> center = triangle.geometricCenter();
    EXPECT_NEAR(center.x, 1.0, 1e-9);
    EXPECT_NEAR(center.y, 1.0, 1e-9);
}

TEST(TriangleTest, Equality) {
    Triangle<double> t1(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    Triangle<double> t2(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    EXPECT_TRUE(t1 == t2);
}

TEST(SquareTest, AreaCalculation) {
    Square<double> square(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );
    
    EXPECT_NEAR(static_cast<double>(square), 1.0, 1e-9);
}

TEST(SquareTest, GeometricCenter) {
    Square<double> square(
        Point<double>(0, 0),
        Point<double>(2, 0),
        Point<double>(2, 2),
        Point<double>(0, 2)
    );
    
    Point<double> center = square.geometricCenter();
    EXPECT_NEAR(center.x, 1.0, 1e-9);
    EXPECT_NEAR(center.y, 1.0, 1e-9);
}

TEST(OctagonTest, AreaCalculation) {
    Octagon<double> octagon(
        Point<double>(1.0, 0.0),
        Point<double>(0.707, 0.707),
        Point<double>(0.0, 1.0),
        Point<double>(-0.707, 0.707),
        Point<double>(-1.0, 0.0),
        Point<double>(-0.707, -0.707),
        Point<double>(0.0, -1.0),
        Point<double>(0.707, -0.707)
    );
    
    double area = static_cast<double>(octagon);
    EXPECT_GT(area, 0);
    EXPECT_NEAR(area, 2.828, 0.001);
}

TEST(ArrayTest, AddAndRemove) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    auto triangle = std::make_shared<Triangle<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    figures.add(std::move(triangle));
    EXPECT_EQ(figures.size(), 1);
    
    figures.remove(0);
    EXPECT_EQ(figures.size(), 0);
}

TEST(ArrayTest, TotalArea) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    auto triangle = std::make_shared<Triangle<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    auto square = std::make_shared<Square<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(1, 1),
        Point<double>(0, 1)
    );
    
    figures.add(std::move(triangle));
    figures.add(std::move(square));
    
    double total_area = figures.total_area();
    EXPECT_NEAR(total_area, 1.5, 1e-9);
}

TEST(ArrayTest, IndexAccess) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    auto triangle = std::make_shared<Triangle<double>>(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    figures.add(std::move(triangle));
    
    EXPECT_NO_THROW({
        auto& fig = figures[0];
        EXPECT_GT(static_cast<double>(*fig), 0);
    });
    
    EXPECT_THROW({
        auto& fig = figures[1];
    }, std::out_of_range);
}

TEST(ArrayTest, DifferentTypes) {
    Array<double> simpleArray;
    simpleArray.add(5.5);
    simpleArray.add(3.2);
    
    EXPECT_NEAR(simpleArray.total_area(), 8.7, 1e-9);
}

TEST(CloneTest, TriangleClone) {
    Triangle<double> original(
        Point<double>(0, 0),
        Point<double>(1, 0),
        Point<double>(0, 1)
    );
    
    auto clone = original.clone();
    EXPECT_TRUE(original == *clone);
    EXPECT_NEAR(static_cast<double>(original), static_cast<double>(*clone), 1e-9);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}