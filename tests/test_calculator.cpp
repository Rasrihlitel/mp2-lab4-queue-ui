#include "../lab3/Calculator.h"
#include "gtest.h"
#include <cmath>
#include <string>

double evalPostfix(const std::string& expr) {
	Calculator calc;
	calc.setInfix(expr);
	calc.infixToCont();
	calc.toPostFix();
	return calc.calcPostFix();
}

TEST(Calculator, can_set_infix) {
	Calculator calc;
	std::string str = "(2+6)/4";
	ASSERT_NO_THROW(calc.setInfix(str));
}

TEST(Calculator, can_parse_infix) {
	Calculator calc;
	calc.setInfix("(2+6)/4");
	ASSERT_NO_THROW(calc.infixToCont());
}

TEST(Calculator, can_convert_to_postfix) {
	Calculator calc;
	calc.setInfix("(2+6)/4");
	calc.infixToCont();
	ASSERT_NO_THROW(calc.toPostFix());
}

TEST(Calculator, can_calculate_postfix) {
	Calculator calc;
	calc.setInfix("(2+6)/4");
	calc.infixToCont();
	calc.toPostFix();
	ASSERT_NO_THROW(calc.calcPostFix());
}

TEST(Calculator, can_add_numbers) {
	EXPECT_NEAR(evalPostfix("2+3"), 5, 1e-9);
}

TEST(Calculator, can_subtract_numbers) {
	EXPECT_NEAR(evalPostfix("7-4"), 3, 1e-9);
}

TEST(Calculator, can_multiply_numbers) {
	EXPECT_NEAR(evalPostfix("6*7"), 42, 1e-9);
}

TEST(Calculator, can_divide_numbers) {
	EXPECT_NEAR(evalPostfix("8/2"), 4, 1e-9);
}

TEST(Calculator, can_divide_with_fraction) {
	EXPECT_NEAR(evalPostfix("7/2"), 3.5, 1e-9);
}

TEST(Calculator, can_raise_to_power) {
	EXPECT_NEAR(evalPostfix("2^10"), 1024, 1e-9);
}

TEST(Calculator, can_calculate_decimal_numbers) {
	EXPECT_NEAR(evalPostfix("1.5+2.25"), 3.75, 1e-9);
}

TEST(Calculator, can_calculate_with_parentheses) {
	EXPECT_NEAR(evalPostfix("(2+3)*4"), 20, 1e-9);
}

TEST(Calculator, can_calculate_with_nested_parentheses) {
	EXPECT_NEAR(evalPostfix("((2+3)*4)-5"), 15, 1e-9);
}

TEST(Calculator, can_calculate_sin) {
	EXPECT_NEAR(evalPostfix("sin(0)"), 0, 1e-9);
}

TEST(Calculator, can_calculate_cos) {
	EXPECT_NEAR(evalPostfix("cos(0)"), 1, 1e-9);
}

TEST(Calculator, can_calculate_tg) {
	EXPECT_NEAR(evalPostfix("tg(0)"), 0, 1e-9);
}

TEST(Calculator, can_calculate_sqrt) {
	EXPECT_NEAR(evalPostfix("sqrt(16)"), 4, 1e-9);
}

TEST(Calculator, can_calculate_abs) {
	EXPECT_NEAR(evalPostfix("abs(0-5)"), 5, 1e-9);
}

TEST(Calculator, can_calculate_ln) {
	EXPECT_NEAR(evalPostfix("ln(1)"), 0, 1e-9);
}

TEST(Calculator, can_calculate_nested_function) {
	EXPECT_NEAR(evalPostfix("sqrt(sqrt(16))"), 2, 1e-9);
}

TEST(Calculator, can_calculate_function_with_expression) {
	EXPECT_NEAR(evalPostfix("sqrt(1+3*5)"), 4, 1e-9);
}

TEST(Calculator, can_calculate_sin_of_cos) {
	EXPECT_NEAR(evalPostfix("sin(cos(0))"), std::sin(1.0), 1e-9);
}

TEST(Calculator, multiplication_has_higher_priority_than_addition) {
	EXPECT_NEAR(evalPostfix("2+3*4"), 14, 1e-9);
}

TEST(Calculator, addition_after_multiplication) {
	EXPECT_NEAR(evalPostfix("2*3+4"), 10, 1e-9);
}

TEST(Calculator, mixed_priorities) {
	EXPECT_NEAR(evalPostfix("2+3*4-5/5"), 13, 1e-9);
}

TEST(Calculator, parentheses_change_priority) {
	EXPECT_NEAR(evalPostfix("(2+3)*(4-1)"), 15, 1e-9);
}

TEST(Calculator, power_has_higher_priority_than_multiplication) {
	EXPECT_NEAR(evalPostfix("2*3^2"), 18, 1e-9);
}

TEST(Calculator, power_before_addition) {
	EXPECT_NEAR(evalPostfix("2^3+1"), 9, 1e-9);
}

TEST(Calculator, subtraction_is_left_associative) {
	EXPECT_NEAR(evalPostfix("10-3-2"), 5, 1e-9);
}

TEST(Calculator, division_is_left_associative) {
	EXPECT_NEAR(evalPostfix("100/10/2"), 5, 1e-9);
}

TEST(Calculator, power_in_parentheses) {
	EXPECT_NEAR(evalPostfix("(2^3)^2"), 64, 1e-9);
}

TEST(Calculator, can_calculate_expression_with_functions) {
	EXPECT_NEAR(evalPostfix("sin(0)+cos(0)"), 1, 1e-9);
}

TEST(Calculator, can_calculate_expression_with_two_functions) {
	EXPECT_NEAR(evalPostfix("2*sqrt(16)-tg(0)"), 8, 1e-9);
}

TEST(Calculator, can_calculate_function_with_complex_argument) {
	EXPECT_NEAR(evalPostfix("sqrt(1+3*5)+cos(1-1)"), 5, 1e-9);
}

TEST(Calculator, can_calculate_abs_and_ln) {
	EXPECT_NEAR(evalPostfix("abs(0-10)+ln(1)"), 10, 1e-9);
}

TEST(Calculator, can_calculate_sqrt_of_expression) {
	EXPECT_NEAR(evalPostfix("sqrt(2^2+3^2)"), std::sqrt(13.0), 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_1) {
	EXPECT_NEAR(evalPostfix("((2+3)*4-6)/2"), 7, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_2) {
	EXPECT_NEAR(evalPostfix("2*(3+4*(5-2))-1"), 29, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_3) {
	EXPECT_NEAR(evalPostfix("((1+2)*(3+4))/(5-2)"), 7, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_4) {
	double x = 1 + 2 * (3 + 4 * (5 + 6));
	EXPECT_EQ(evalPostfix("1+2*(3+4*(5+6))"), x);
}

TEST(Calculator, can_calculate_complex_expression_5) {
	EXPECT_NEAR(evalPostfix("(2+3)*(4+5)*(6-3)"), 135, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_6) {
	EXPECT_NEAR(evalPostfix("2*(sqrt(16)+3)-4"), 10, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_7) {
	EXPECT_NEAR(evalPostfix("((2+3)*2)^2"), 100, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_8) {
	EXPECT_NEAR(evalPostfix("10/(2+3)*4"), 8, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_9) {
	EXPECT_NEAR(evalPostfix("sqrt(16)+sqrt(9)*2"), 10, 1e-9);
}

TEST(Calculator, can_calculate_complex_expression_10) {
	EXPECT_NEAR(evalPostfix("sqrt((3+4)*(5-1))"), std::sqrt(28.0), 1e-9);
}

TEST(Calculator, can_calculate_deeply_nested_expression) {
	EXPECT_NEAR(evalPostfix("1+(2+(3+(4+(5+6))))"), 21, 1e-9);
}

TEST(Calculator, can_calculate_expression_with_many_operations) {
	EXPECT_NEAR(evalPostfix("1+2+3+4+5+6+7+8+9+10"), 55, 1e-9);
}

TEST(Calculator, can_calculate_expression_with_many_multiplications) {
	EXPECT_NEAR(evalPostfix("2*3*4*5"), 120, 1e-9);
}

TEST(Calculator, can_calculate_expression_with_many_subtractions) {
	EXPECT_NEAR(evalPostfix("100-10-20-30"), 40, 1e-9);
}

TEST(Calculator, can_calculate_expression_with_many_divisions) {
	EXPECT_NEAR(evalPostfix("100/2/5/2"), 5, 1e-9);
}

TEST(Calculator, throws_on_unbalanced_open_bracket) {
	EXPECT_THROW(evalPostfix("(1+2"), const char*);
}

TEST(Calculator, throws_on_unbalanced_close_bracket) {
	EXPECT_THROW(evalPostfix("1+2)"), const char*);
}

TEST(Calculator, throws_on_empty_expression) {
	EXPECT_THROW(evalPostfix(""), const char*);
}

TEST(Calculator, throws_on_function_without_bracket) {
	EXPECT_THROW(evalPostfix("sin1+2"), const char*);
}

TEST(Calculator, throws_on_sqrt_of_negative_number) {
	EXPECT_THROW(evalPostfix("sqrt(0-4)"), const char*);
}

TEST(Calculator, throws_on_ln_of_zero) {
	EXPECT_THROW(evalPostfix("ln(0)"), const char*);
}

TEST(Calculator, throws_on_unknown_function) {
	EXPECT_ANY_THROW(evalPostfix("foo(1)"));
}
