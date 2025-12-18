#include <gtest/gtest.h>
#include <cmath>
#include "../src/Point.hpp"
#include "../src/Figure.hpp"
#include "../src/Triangle.hpp"
#include "../src/Square.hpp"
#include "../src/Rectangle.hpp"
#include "../src/Array.hpp"

TEST(PointTest, DefaultConstructor) {
    Point<int> p;
    EXPECT_EQ(p.x(), 0);
    EXPECT_EQ(p.y(), 0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point<double> p(3.5, 4.5);
    EXPECT_DOUBLE_EQ(p.x(), 3.5);
    EXPECT_DOUBLE_EQ(p.y(), 4.5);
}

TEST(PointTest, CopyConstructor) {
    Point<int> p1(5, 10);
    Point<int> p2(p1);
    EXPECT_EQ(p2.x(), 5);
    EXPECT_EQ(p2.y(), 10);
}

TEST(PointTest, Distance) {
    Point<int> p1(0, 0);
    Point<int> p2(3, 4);
    EXPECT_DOUBLE_EQ(p1.dist(p2), 5.0);
}

TEST(PointTest, Equality) {
    Point<int> p1(5, 5);
    Point<int> p2(5, 5);
    Point<int> p3(5, 6);
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(TriangleTest, Area) {
    Triangle<double> t(0, 0, 10);
    double side = 10 * std::sqrt(3);
    double expected = (std::sqrt(3) / 4) * side * side;
    EXPECT_NEAR(t.area(), expected, 0.1);
}

TEST(TriangleTest, Center) {
    Triangle<double> t(5, 5, 10);
    Point<double> c = t.center();
    EXPECT_NEAR(c.x(), 5.0, 0.01);
    EXPECT_NEAR(c.y(), 5.0, 0.01);
}

TEST(TriangleTest, VertexCount) {
    Triangle<int> t(0, 0, 5);
    EXPECT_EQ(t.vertCount(), 3u);
}

TEST(SquareTest, Area) {
    Square<double> s(0, 0, 10);
    double side = 10 * std::sqrt(2);
    double expected = side * side;
    EXPECT_NEAR(s.area(), expected, 0.01);
}

TEST(SquareTest, Center) {
    Square<double> s(3, 7, 5);
    Point<double> c = s.center();
    EXPECT_NEAR(c.x(), 3.0, 0.01);
    EXPECT_NEAR(c.y(), 7.0, 0.01);
}

TEST(SquareTest, VertexCount) {
    Square<int> s(0, 0, 5);
    EXPECT_EQ(s.vertCount(), 4u);
}

TEST(SquareTest, CopyConstructor) {
    Square<double> s1(0, 0, 10);
    Square<double> s2(s1);
    EXPECT_DOUBLE_EQ(s1.area(), s2.area());
}

TEST(SquareTest, Comparison) {
    Square<double> s1(0, 0, 10);
    Square<double> s2(5, 5, 10);
    Square<double> s3(0, 0, 5);
    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 == s3);
}

TEST(SquareTest, DoubleConversion) {
    Square<double> s(0, 0, 10);
    double a = static_cast<double>(s);
    EXPECT_DOUBLE_EQ(a, s.area());
}

TEST(RectangleTest, Area) {
    Rectangle<double> r(0, 0, 10, 2.0);
    double h = 20 / std::sqrt(5);
    double w = 2 * h;
    double expected = w * h;
    EXPECT_NEAR(r.area(), expected, 0.1);
}

TEST(RectangleTest, Center) {
    Rectangle<double> r(4, 6, 8, 1.5);
    Point<double> c = r.center();
    EXPECT_NEAR(c.x(), 4.0, 0.01);
    EXPECT_NEAR(c.y(), 6.0, 0.01);
}

TEST(RectangleTest, VertexCount) {
    Rectangle<int> r(0, 0, 5, 2.0);
    EXPECT_EQ(r.vertCount(), 4u);
}

TEST(ArrayTest, PushAndSize) {
    Array<int> arr;
    EXPECT_EQ(arr.size(), 0u);
    arr.add(10);
    arr.add(20);
    arr.add(30);
    EXPECT_EQ(arr.size(), 3u);
}

TEST(ArrayTest, Access) {
    Array<int> arr;
    arr.add(100);
    arr.add(200);
    EXPECT_EQ(arr[0], 100);
    EXPECT_EQ(arr[1], 200);
}

TEST(ArrayTest, Delete) {
    Array<int> arr;
    arr.add(1);
    arr.add(2);
    arr.add(3);
    arr.del(1);
    EXPECT_EQ(arr.size(), 2u);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);
}

TEST(ArrayTest, OutOfRange) {
    Array<int> arr;
    arr.add(5);
    EXPECT_THROW(arr[10], std::out_of_range);
    EXPECT_THROW(arr.del(10), std::out_of_range);
}

TEST(ArrayTest, MoveConstructor) {
    Array<int> arr1;
    arr1.add(1);
    arr1.add(2);
    Array<int> arr2 = std::move(arr1);
    EXPECT_EQ(arr2.size(), 2u);
    EXPECT_EQ(arr1.size(), 0u);
}

TEST(ArrayTest, CopyConstructor) {
    Array<int> arr1;
    arr1.add(10);
    arr1.add(20);
    Array<int> arr2(arr1);
    EXPECT_EQ(arr2.size(), 2u);
    EXPECT_EQ(arr2[0], 10);
    EXPECT_EQ(arr2[1], 20);
}

TEST(ArrayTest, SharedPtrFigures) {
    Array<std::shared_ptr<Figure<double>>> arr;
    arr.add(std::make_shared<Triangle<double>>(0, 0, 5));
    arr.add(std::make_shared<Square<double>>(0, 0, 5));
    arr.add(std::make_shared<Rectangle<double>>(0, 0, 5, 2.0));
    EXPECT_EQ(arr.size(), 3u);
    double total = 0;
    for (size_t i = 0; i < arr.size(); ++i)
        total += arr[i]->area();
    EXPECT_GT(total, 0);
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
