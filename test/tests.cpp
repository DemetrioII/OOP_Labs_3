#include <gtest/gtest.h>
#include "../include/Figure.h"
#include "../include/Rectangle.h"
#include "../include/Square.h"
#include "../include/Trapezium.h"

TEST(PointTest, DefaultConstructor) {
    Point p;
    EXPECT_DOUBLE_EQ(p.x, 0.0);
    EXPECT_DOUBLE_EQ(p.y, 0.0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point p(3.5, 2.7);
    EXPECT_DOUBLE_EQ(p.x, 3.5);
    EXPECT_DOUBLE_EQ(p.y, 2.7);
}

TEST(PointTest, EqualityOperator) {
    Point p1(1.0, 2.0);
    Point p2(1.0, 2.0);
    Point p3(1.5, 2.0);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(PointTest, InequalityOperator) {
    Point p1(1.0, 2.0);
    Point p2(1.5, 2.0);
    
    EXPECT_TRUE(p1 != p2);
    EXPECT_FALSE(p1 != p1);
}

TEST(FigureTest, DefaultConstructor) {
    Figure f;
    for (int i = 0; i < 4; ++i) {
        EXPECT_DOUBLE_EQ(f.p[i].x, 0.0);
        EXPECT_DOUBLE_EQ(f.p[i].y, 0.0);
    }
}

TEST(FigureTest, ParameterizedConstructor) {
    Point p1(0, 0), p2(1, 0), p3(1, 1), p4(0, 1);
    Figure f(p1, p2, p3, p4);
    
    EXPECT_TRUE(f.p[0] == p1);
    EXPECT_TRUE(f.p[1] == p2);
    EXPECT_TRUE(f.p[2] == p3);
    EXPECT_TRUE(f.p[3] == p4);
}

TEST(FigureTest, EqualityOperator) {
    Point p1(0, 0), p2(1, 0), p3(1, 1), p4(0, 1);
    Figure f1(p1, p2, p3, p4);
    Figure f2(p1, p2, p3, p4);
    Figure f3(p1, p2, p3, Point(0, 2));
    
    EXPECT_TRUE(f1 == f2);
    EXPECT_FALSE(f1 == f3);
}

TEST(RectangleTest, ConstructorWithPoints) {
    Point p1(0, 0), p2(4, 0), p3(4, 3), p4(0, 3);
    Rectangle rect(p1, p2, p3, p4);
    
    EXPECT_DOUBLE_EQ(rect.width, 4.0);
    EXPECT_DOUBLE_EQ(rect.height, 3.0);
}

TEST(RectangleTest, AreaCalculation) {
    Point p1(0, 0), p2(5, 0), p3(5, 4), p4(0, 4);
    Rectangle rect(p1, p2, p3, p4);
    
    double area = static_cast<double>(rect);
    EXPECT_DOUBLE_EQ(area, 20.0);
}

TEST(RectangleTest, EqualityOperator) {
    Point p1(0, 0), p2(3, 0), p3(3, 2), p4(0, 2);
    Rectangle rect1(p1, p2, p3, p4);
    Rectangle rect2(p1, p2, p3, p4);
    
    EXPECT_TRUE(rect1 == rect2);
}

TEST(SquareTest, ConstructorWithPoints) {
    Point p1(0, 0), p2(4, 0), p3(4, 4), p4(0, 4);
    Square square(p1, p2, p3, p4);
    
    EXPECT_DOUBLE_EQ(square.width, 4.0);
    EXPECT_DOUBLE_EQ(square.height, 4.0);
}

TEST(SquareTest, AreaCalculation) {
    Point p1(0, 0), p2(5, 0), p3(5, 5), p4(0, 5);
    Square square(p1, p2, p3, p4);
    
    double area = static_cast<double>(square);
    EXPECT_DOUBLE_EQ(area, 25.0); 
}

TEST(SquareTest, SquareIsRectangle) {
    Point p1(0, 0), p2(3, 0), p3(3, 3), p4(0, 3);
    Square square(p1, p2, p3, p4);
    
    Figure* figure = &square;
    Rectangle* rect = &square;
    
    EXPECT_NE(figure, nullptr);
    EXPECT_NE(rect, nullptr);
}

TEST(TrapeziumTest, ConstructorWithPoints) {
    Point p1(0, 0), p2(2, 0), p3(3, 2), p4(1, 2);
    Trapezium trap(p1, p2, p3, p4);
    
    SUCCEED();
}

TEST(TrapeziumTest, AreaCalculation) {
    Point p1(0, 0), p2(2, 0), p3(3, 2), p4(0, 2);
    Trapezium trap(p1, p2, p3, p4);
    
    double area = static_cast<double>(trap);
    EXPECT_NEAR(area, 5.0, 0.001);
}

TEST(PolymorphismTest, FigurePointerToRectangle) {
    Point p1(0, 0), p2(3, 0), p3(3, 2), p4(0, 2);
    Rectangle rect(p1, p2, p3, p4);
    Figure* figure = &rect;
    
    EXPECT_NE(figure, nullptr);
}

TEST(PolymorphismTest, FigurePointerToSquare) {
    Point p1(0, 0), p2(4, 0), p3(4, 4), p4(0, 4);
    Square square(p1, p2, p3, p4);
    Figure* figure = &square;
    
    EXPECT_NE(figure, nullptr);
}

TEST(PolymorphismTest, FigurePointerToTrapezium) {
    Point p1(0, 0), p2(2, 0), p3(3, 2), p4(1, 2);
    Trapezium trap(p1, p2, p3, p4);
    Figure* figure = &trap;
    
    EXPECT_NE(figure, nullptr);
}

TEST(DestructorTest, VirtualDestructorWorks) {
    Point p1(0, 0), p2(3, 0), p3(3, 2), p4(0, 2);
    
    Figure* rect = new Rectangle(p1, p2, p3, p4);
    Figure* square = new Square(p1, p2, p3, p4);
    Figure* trap = new Trapezium(p1, p2, p3, p4);
    
    delete rect;
    delete square;
    delete trap;
    
    SUCCEED(); 
}

TEST(ConversionTest, RectangleToDouble) {
    Point p1(0, 0), p2(5, 0), p3(5, 3), p4(0, 3);
    Rectangle rect(p1, p2, p3, p4);
    
    double area = static_cast<double>(rect);
    EXPECT_DOUBLE_EQ(area, 15.0);
}

TEST(ConversionTest, SquareToDouble) {
    Point p1(0, 0), p2(4, 0), p3(4, 4), p4(0, 4);
    Square square(p1, p2, p3, p4);
    
    double area = static_cast<double>(square);
    EXPECT_DOUBLE_EQ(area, 16.0);
}

TEST(EdgeCaseTest, ZeroSizeRectangle) {
    Point p1(0, 0), p2(0, 0), p3(0, 0), p4(0, 0);
    Rectangle rect(p1, p2, p3, p4);
    
    double area = static_cast<double>(rect);
    EXPECT_DOUBLE_EQ(area, 0.0);
}

TEST(EdgeCaseTest, NegativeCoordinates) {
    Point p1(-2, -2), p2(2, -2), p3(2, 2), p4(-2, 2);
    Square square(p1, p2, p3, p4);
    
    double area = static_cast<double>(square);
    EXPECT_DOUBLE_EQ(area, 16.0); 
}

TEST(CopyMoveTest, RectangleCopyConstructor) {
    Point p1(0, 0), p2(4, 0), p3(4, 3), p4(0, 3);
    Rectangle rect1(p1, p2, p3, p4);
    Rectangle rect2(rect1);
    
    EXPECT_TRUE(rect1 == rect2);
    EXPECT_DOUBLE_EQ(static_cast<double>(rect1), static_cast<double>(rect2));
}

TEST(CopyMoveTest, RectangleCopyAssignment) {
    Point p1(0, 0), p2(4, 0), p3(4, 3), p4(0, 3);
    Point p5(1, 1), p6(5, 1), p7(5, 4), p8(1, 4);
    Rectangle rect1(p1, p2, p3, p4);
    Rectangle rect2(p5, p6, p7, p8);
    
    rect2 = rect1; 
    
    EXPECT_TRUE(rect1 == rect2);
    EXPECT_DOUBLE_EQ(static_cast<double>(rect1), static_cast<double>(rect2));
}

TEST(CopyMoveTest, SquareMoveConstructor) {
    Point p1(0, 0), p2(3, 0), p3(3, 3), p4(0, 3);
    Square square1(p1, p2, p3, p4);
    double originalArea = static_cast<double>(square1);
    
    Square square2(std::move(square1)); 
    
    EXPECT_DOUBLE_EQ(static_cast<double>(square2), originalArea);
}

TEST(InputOutputTest, PointOutput) {
    Point p(2.5, 3.7);
    std::stringstream ss;
    ss << p.x << " " << p.y;
    
    double x, y;
    ss >> x >> y;
    
    EXPECT_DOUBLE_EQ(x, 2.5);
    EXPECT_DOUBLE_EQ(y, 3.7);
}

TEST(InputOutputTest, FigureOutput) {
    Point p1(0, 0), p2(1, 0), p3(1, 1), p4(0, 1);
    Figure f(p1, p2, p3, p4);
    
    std::stringstream ss;
    ss << f; 

    std::string output = ss.str();
    EXPECT_TRUE(output.find("0") != std::string::npos);
    EXPECT_TRUE(output.find("1") != std::string::npos);
}

TEST(EdgeCaseTest, VerySmallRectangle) {
    Point p1(0, 0), p2(0.001, 0), p3(0.001, 0.001), p4(0, 0.001);
    Rectangle rect(p1, p2, p3, p4);
    
    double area = static_cast<double>(rect);
    EXPECT_NEAR(area, 0.000001, 0.0000001);
}

TEST(EdgeCaseTest, LargeCoordinates) {
    Point p1(0, 0), p2(1000, 0), p3(1000, 1000), p4(0, 1000);
    Square square(p1, p2, p3, p4);
    
    double area = static_cast<double>(square);
    EXPECT_DOUBLE_EQ(area, 1000000.0);
}

TEST(PrecisionTest, RectangleAreaPrecision) {
    Point p1(0, 0), p2(2.5, 0), p3(2.5, 1.7), p4(0, 1.7);
    Rectangle rect(p1, p2, p3, p4);
    
    double area = static_cast<double>(rect);
    EXPECT_NEAR(area, 4.25, 0.0001); 
}

TEST(PrecisionTest, TrapeziumAreaPrecision) {
    Point p1(0, 0), p2(3, 0), p3(2, 2), p4(1, 2);
    Trapezium trap(p1, p2, p3, p4);
    
    double area = static_cast<double>(trap);
    EXPECT_NEAR(area, 4.0, 0.001);
}

TEST(PointTest, ComparisonWithTolerance) {
    Point p1(1.0, 2.0);
    Point p2(1.0005, 2.0005); 
    Point p3(1.002, 2.0);     
    
    EXPECT_TRUE(p1 == p2);  
    EXPECT_FALSE(p1 == p3); 
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}