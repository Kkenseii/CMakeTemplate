// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>
#include <string>

#include "../lib_math_calc/calculator.h"

static double calc(const std::string& text) {
  Expression e(text);
  return e.calculate();
}

TEST(MathFunctionsTest, SeriesMatchStandardFunctions) {
  for (double x = -20.0; x <= 20.0; x += 0.37) {
    EXPECT_NEAR(my_sin(x), std::sin(x), 1e-12);
    EXPECT_NEAR(my_cos(x), std::cos(x), 1e-12);
    EXPECT_NEAR(my_exp(x / 4.0), std::exp(x / 4.0),
                1e-10 * std::exp(x / 4.0));
  }
  EXPECT_NEAR(my_tg(1.0), std::tan(1.0), 1e-12);
  EXPECT_NEAR(my_ctg(1.0), 1.0 / std::tan(1.0), 1e-12);
  EXPECT_NEAR(my_ln(10.0), std::log(10.0), 1e-12);
  EXPECT_NEAR(my_ln(0.001), std::log(0.001), 1e-12);
}

TEST(MathFunctionsTest, DomainErrors) {
  EXPECT_THROW(my_ln(0.0), std::domain_error);
  EXPECT_THROW(my_ctg(0.0), std::domain_error);
  EXPECT_THROW(my_tg(1.5707963267948966), std::domain_error);
  EXPECT_THROW(my_pow(0.0, -1.0), std::domain_error);
  EXPECT_THROW(my_pow(-8.0, 0.5), std::domain_error);
}

TEST(MathFunctionsTest, Power) {
  EXPECT_DOUBLE_EQ(my_pow(2.0, 10.0), 1024.0);
  EXPECT_DOUBLE_EQ(my_pow(2.0, -2.0), 0.25);
  EXPECT_DOUBLE_EQ(my_pow(-2.0, 3.0), -8.0);
  EXPECT_DOUBLE_EQ(my_pow(0.0, 0.0), 1.0);
  EXPECT_NEAR(my_pow(2.0, 0.5), std::sqrt(2.0), 1e-12);
}

TEST(ParserTest, LexemTypes) {
  List<Lexem> l = parse_lexems("-x_1 * sin(y + 7.5)");
  EXPECT_EQ(l.size(), 9u);
  List<Lexem>::iterator it = l.begin();
  EXPECT_EQ((*it).type, UnOperator);
  ++it;
  EXPECT_EQ((*it).type, Variable);
  EXPECT_EQ((*it).name, "x_1");
  ++it;
  EXPECT_EQ((*it).type, Operator);
  ++it;
  EXPECT_EQ((*it).type, Function);
  it += 4;
  EXPECT_EQ((*it).type, Constant);
  EXPECT_DOUBLE_EQ((*it).value, 7.5);
}

TEST(ParserTest, MinusIsUnaryOrBinaryByContext) {
  List<Lexem> l = parse_lexems("2-(-3)");
  List<Lexem>::iterator it = l.begin();
  ++it;
  EXPECT_EQ((*it).type, Operator);
  it += 2;
  EXPECT_EQ((*it).type, UnOperator);
}

TEST(ParserTest, BarsBecomeAbs) {
  List<Lexem> l = parse_lexems("|x|");
  EXPECT_EQ(l.size(), 4u);
  EXPECT_EQ(l.front().name, "abs");
  EXPECT_EQ(l.back().type, ClosedBrecket);
}

TEST(ParserTest, SymbolErrors) {
  EXPECT_THROW(parse_lexems("3.14.3"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("3."), std::invalid_argument);
  EXPECT_THROW(parse_lexems(".5"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("Sin(1)"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("sinus(1)"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("x4"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("X"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("x_"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("2 & 3"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("2 % 3"), std::invalid_argument);
  EXPECT_THROW(parse_lexems("   "), std::invalid_argument);
}

TEST(ParserTest, ErrorMessageHasPositionAndCaret) {
  try {
    parse_lexems("x + y * (x^2 - 16*)x$");
    FAIL();
  } catch (const std::invalid_argument& e) {
    const std::string message = e.what();
    EXPECT_NE(message.find("Input expression: x + y * (x^2 - 16*)x$"),
              std::string::npos);
    EXPECT_NE(message.find("at 21 symbol"), std::string::npos);
    EXPECT_NE(message.find(std::string(18 + 20, ' ') + "^"),
              std::string::npos);
  }
}

TEST(RpnTest, Order) {
  EXPECT_EQ(Expression("3+4*2").rpn_string(), "3 4 2 * +");
  EXPECT_EQ(Expression("(3+4)*2").rpn_string(), "3 4 + 2 *");
  EXPECT_EQ(Expression("7-3-2").rpn_string(), "7 3 - 2 -");
  EXPECT_EQ(Expression("2^3^2").rpn_string(), "2 3 2 ^ ^");
  EXPECT_EQ(Expression("-2^2").rpn_string(), "2 2 ^ u-");
  EXPECT_EQ(Expression("sin(x)+1").rpn_string(), "x sin 1 +");
  EXPECT_EQ(Expression("-x*y").rpn_string(), "x u- y *");
}

TEST(RpnTest, OrderErrors) {
  EXPECT_THROW(Expression("2++3"), std::invalid_argument);
  EXPECT_THROW(Expression("2*+3"), std::invalid_argument);
  EXPECT_THROW(Expression("*2"), std::invalid_argument);
  EXPECT_THROW(Expression("2*"), std::invalid_argument);
  EXPECT_THROW(Expression("2 3"), std::invalid_argument);
  EXPECT_THROW(Expression("2x"), std::invalid_argument);
  EXPECT_THROW(Expression("2(3)"), std::invalid_argument);
  EXPECT_THROW(Expression("()"), std::invalid_argument);
  EXPECT_THROW(Expression("(2+3"), std::invalid_argument);
  EXPECT_THROW(Expression("2+3)"), std::invalid_argument);
  EXPECT_THROW(Expression(")2+3("), std::invalid_argument);
  EXPECT_THROW(Expression("sin 2"), std::invalid_argument);
  EXPECT_THROW(Expression("sin"), std::invalid_argument);
  EXPECT_THROW(Expression("(2+)"), std::invalid_argument);
  EXPECT_THROW(Expression("|2"), std::invalid_argument);
}

TEST(ExpressionTest, Arithmetic) {
  EXPECT_DOUBLE_EQ(calc("3+4*2"), 11.0);
  EXPECT_DOUBLE_EQ(calc("(3+4)*2"), 14.0);
  EXPECT_DOUBLE_EQ(calc("10/4"), 2.5);
  EXPECT_DOUBLE_EQ(calc("7-3-2"), 2.0);
  EXPECT_DOUBLE_EQ(calc("2^3^2"), 512.0);
  EXPECT_DOUBLE_EQ(calc("-2^2"), -4.0);
  EXPECT_DOUBLE_EQ(calc("2^-1"), 0.5);
  EXPECT_DOUBLE_EQ(calc("--3"), 3.0);
  EXPECT_DOUBLE_EQ(calc("2*-3"), -6.0);
  EXPECT_DOUBLE_EQ(calc("  1.5 +  2.25 "), 3.75);
}

TEST(ExpressionTest, Functions) {
  EXPECT_NEAR(calc("sin(1)"), std::sin(1.0), 1e-12);
  EXPECT_NEAR(calc("cos(2)^2 + sin(2)^2"), 1.0, 1e-12);
  EXPECT_NEAR(calc("tg(1)"), std::tan(1.0), 1e-12);
  EXPECT_NEAR(calc("ctg(1)"), 1.0 / std::tan(1.0), 1e-12);
  EXPECT_NEAR(calc("ln(exp(3))"), 3.0, 1e-12);
  EXPECT_DOUBLE_EQ(calc("abs(-3)"), 3.0);
  EXPECT_DOUBLE_EQ(calc("|-3| + |2-5|"), 6.0);
  EXPECT_NEAR(calc("sin(sin(1))"), std::sin(std::sin(1.0)), 1e-12);
}

TEST(ExpressionTest, NestedBars) {
  Expression e("||x|-5|");
  e.set_variable("x", -2.0);
  EXPECT_DOUBLE_EQ(e.calculate(), 3.0);
}

TEST(ExpressionTest, ExpressionFromTask) {
  Expression e("x_1 * sin(y + 7) + y * (-|x_2 - 17| + 23)");
  EXPECT_EQ(e.variable_names().size(), 3u);
  EXPECT_EQ(e.variable_names()[0], "x_1");
  EXPECT_EQ(e.variable_names()[1], "y");
  EXPECT_EQ(e.variable_names()[2], "x_2");
  e.set_variable("x_1", 2.0);
  e.set_variable("x_2", 20.0);
  e.set_variable("y", 1.0);
  EXPECT_NEAR(e.calculate(), 2.0 * std::sin(8.0) + 20.0, 1e-12);
}

TEST(ExpressionTest, Variables) {
  Expression e("x + y");
  EXPECT_FALSE(e.has_value("x"));
  EXPECT_THROW(e.calculate(), std::invalid_argument);
  e.set_variable("x", 1.0);
  e.set_variable("y", 2.0);
  EXPECT_DOUBLE_EQ(e.calculate(), 3.0);
  e.set_variable("x", 10.0);
  EXPECT_DOUBLE_EQ(e.calculate(), 12.0);
}

TEST(ExpressionTest, MathErrors) {
  EXPECT_THROW(calc("1/0"), std::domain_error);
  EXPECT_THROW(calc("ln(0)"), std::domain_error);
  EXPECT_THROW(calc("tg(1.5707963267948966)"), std::domain_error);
  EXPECT_THROW(calc("0^-1"), std::domain_error);
}

TEST(ExpressionTest, NotSetAndWrongNewExpression) {
  Expression empty;
  EXPECT_FALSE(empty.is_set());
  EXPECT_THROW(empty.calculate(), std::invalid_argument);
  Expression e("1+2");
  EXPECT_THROW(e.set_expression("1+"), std::invalid_argument);
  EXPECT_EQ(e.text(), "1+2");
  EXPECT_DOUBLE_EQ(e.calculate(), 3.0);
}

TEST(ExpressionTest, CopyIsIndependent) {
  Expression a("x*2");
  a.set_variable("x", 4.0);
  Expression b(a);
  b.set_variable("x", 5.0);
  EXPECT_DOUBLE_EQ(a.calculate(), 8.0);
  EXPECT_DOUBLE_EQ(b.calculate(), 10.0);
}
