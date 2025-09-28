#include <gtest/gtest.h>
#include "twelve.hpp"

TEST(TwelveTest, DefaultConstructor) {
    Twelve array;
    EXPECT_EQ(Twelve::getSize(array), 1);
    EXPECT_EQ(Twelve::toString(array), "0");
}

TEST(TwelveTest, SizeConstructor) {
    Twelve array(3, 5);
    EXPECT_EQ(Twelve::getSize(array), 3);
    EXPECT_EQ(Twelve::toString(array), "555");
}

TEST(TwelveTest, StringConstructorValid) {
    Twelve array("12A");
    EXPECT_EQ(Twelve::getSize(array), 3);
    EXPECT_EQ(Twelve::toString(array), "12A");
}

TEST(TwelveTest, StringConstructorInvalid) {
    EXPECT_THROW(Twelve string("12G"), std::invalid_argument);
}

TEST(TwelveTest, InitializerListConstructor) {
    Twelve list{1, 2, 10}; 
    EXPECT_EQ(Twelve::getSize(list), 3);
    EXPECT_EQ(Twelve::toString(list), "12A");
}

TEST(TwelveTest, Equals) {
    Twelve n1("12A");
    Twelve n2("12A");
    Twelve n3("12B");
    
    EXPECT_TRUE(Twelve::equals(n1, n2));
    EXPECT_FALSE(Twelve::equals(n1, n3));
}

TEST(TwelveTest, LessThan) {
    Twelve n1("12A");
    Twelve n2("12B");
    Twelve n3("13A");
    
    EXPECT_TRUE(Twelve::lessThan(n1, n2));
    EXPECT_TRUE(Twelve::lessThan(n2, n3));
    EXPECT_FALSE(Twelve::lessThan(n3, n1));
}

TEST(TwelveTest, GreaterThan) {
    Twelve n1("12B");
    Twelve n2("12A");
    Twelve n3("11B");
    
    EXPECT_TRUE(Twelve::greaterThan(n1, n2));
    EXPECT_TRUE(Twelve::greaterThan(n2, n3));
    EXPECT_FALSE(Twelve::greaterThan(n3, n1));
}

TEST(TwelveTest, Addition) {
    Twelve n1("5");
    Twelve n2("7");
    Twelve result_add2 = Twelve::add(n1, n2);
    EXPECT_EQ(Twelve::toString(result_add2), "10");
    
    Twelve n3("A");
    Twelve n4("3");
    Twelve result_add4 = Twelve::add(n3, n4);
    EXPECT_EQ(Twelve::toString(result_add4), "11");
    
    Twelve n5("1B");
    Twelve n6("5");
    Twelve result_add6 = Twelve::add(n5, n6);
    EXPECT_EQ(Twelve::toString(result_add6), "24");
}

TEST(TwelveTest, Subtraction) {
    Twelve n1("A");
    Twelve n2("5");
    Twelve result_sub2 = Twelve::substract(n1, n2);
    EXPECT_EQ(Twelve::toString(result_sub2), "5");
    
    Twelve n3("15");
    Twelve n4("A");
    Twelve result_sub4 = Twelve::substract(n3, n4);
    EXPECT_EQ(Twelve::toString(result_sub4), "7");
}

TEST(TwelveTest, SubtractionNegativeResult) {
    Twelve n1("5");
    Twelve n2("A");
    
    EXPECT_THROW(Twelve::substract(n1, n2), std::invalid_argument);
}

TEST(TwelveTest, ZeroOperations) {
    Twelve zero("0");
    Twelve n("12A");

    Twelve result_sum = Twelve::add(n, zero);
    EXPECT_EQ(Twelve::toString(result_sum), "12A");

    Twelve result_sub = Twelve::substract(n, zero);
    EXPECT_EQ(Twelve::toString(result_sub), "12A");
    
    Twelve result_sub2 = Twelve::substract(zero, zero);
    EXPECT_EQ(Twelve::toString(result_sub2), "0");
}

TEST(TwelveTest, LargeNumbers) {
    Twelve n1("1000000");
    Twelve n2("1");
    Twelve result_sum = Twelve::add(n1, n2);
    EXPECT_EQ(Twelve::toString(result_sum), "1000001");
    
    Twelve result_sub = Twelve::substract(n1, n2);
    EXPECT_EQ(Twelve::toString(result_sub), "BBBBBB");
}

TEST(TwelveTest, CopyConstructor) {
    Twelve orig("12AB");
    Twelve copy(original);
    
    EXPECT_TRUE(Twelve::equals(orig, copy));
    EXPECT_EQ(Twelve::toString(orig), Twelve::toString(copy));
}

TEST(TwelveTest, CopyMethod) {
    Twelve orig("12AB");
    Twelve copy = Twelve::copy(orig);
    
    EXPECT_TRUE(Twelve::equals(orig, copy));
    EXPECT_EQ(Twelve::toString(orig), Twelve::toString(copy));
    EXPECT_NE(&orig, &copy);
}

TEST(TwelveTest, MoveConstructor) {
    Twelve orig("12AB");
    Twelve move(std::move(original));
    
    EXPECT_EQ(Twelve::toString(move), "12AB");
}

TEST(TwelveTest, CompareAbsolute) {
    Twelve n1("12A");
    Twelve n2("12A");
    Twelve n3("12B");
    Twelve n4("123");
    
    EXPECT_EQ(Twelve::compareAbsolute(n1, n2), 0);
    EXPECT_EQ(Twelve::compareAbsolute(n1, n3), -1);
    EXPECT_EQ(Twelve::compareAbsolute(n3, n1), 1);
    EXPECT_EQ(Twelve::compareAbsolute(n4, n1), -1);
}

TEST(TwelveTest, EdgeCases) {
    Twelve maxDigit("B");
    EXPECT_EQ(Twelve::toString(maxDigit), "B");
    
    Twelve LeadZero("001");
    EXPECT_EQ(Twelve::toString(LeadZero), "1");
    
    Twelve empty("");
    EXPECT_EQ(Twelve::toString(empty), "0");
}

TEST(TwelveTest, ArithmeticChain) {
    Twelve a("5");
    Twelve b("3");
    Twelve c("2");
    
    Twelve result1 = Twelve::add(a, b); 
    Twelve result2 = Twelve::add(result1, c); 
    Twelve result3 = Twelve::substract(result2, a); 
    
    EXPECT_EQ(Twelve::toString(result3), "5");
}

TEST(TwelveTest, AdditionWithCarry) {
    Twelve n1("B");
    Twelve n2("1");
    Twelve result = Twelve::add(n1, n2);
    EXPECT_EQ(Twelve::toString(result), "10");
    
    Twelve n3("BB");
    Twelve n4("1");
    Twelve result2 = Twelve::add(n3, n4);
    EXPECT_EQ(Twelve::toString(result2), "100");
}

TEST(TwelveTest, SubtractionWithBorrow) {
    Twelve n1("10");
    Twelve n2("1");
    Twelve result = Twelve::substract(n1, n2);
    EXPECT_EQ(Twelve::toString(result), "B");
    
    Twelve n3("100");
    Twelve n4("1");
    Twelve result2 = Twelve::substract(n3, n4);
    EXPECT_EQ(Twelve::toString(result2), "BB");
}

TEST(TwelveTest, EqualNumbersComparison) {
    Twelve n1("123AB");
    Twelve n2("123AB");
    
    EXPECT_TRUE(Twelve::equals(n1, n2));
    EXPECT_FALSE(Twelve::lessThan(n1, n2));
    EXPECT_FALSE(Twelve::greaterThan(n1, n2));
}

TEST(TwelveTest, DifferentLengthNumbers) {
    Twelve n1("100");
    Twelve n2("99");
    
    EXPECT_TRUE(Twelve::greaterThan(n1, n2));
    EXPECT_FALSE(Twelve::lessThan(n1, n2));
    EXPECT_FALSE(Twelve::equals(n1, n2));
}