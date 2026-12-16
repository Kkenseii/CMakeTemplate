// Copyright 2026 Fomin Egor

#ifndef LIB_CALCULATOR_CALCULATOR_H_
#define LIB_CALCULATOR_CALCULATOR_H_

#include <cfloat>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "../lib_list/list.h"

enum TypeLexem {
  Constant,
  Variable,
  OpenBrecket,
  ClosedBrecket,
  Function,
  Operator,
  UnOperator
};

const int kPriorityAddSub = 1;
const int kPriorityMulDiv = 2;
const int kPriorityUnary = 3;
const int kPriorityPow = 4;
const int kPriorityFunction = 5;

struct Lexem {
  std::string name;
  TypeLexem type;
  double value;
  int priority;
  double (*function)(double);
  size_t position;

  Lexem()
      : name(""), type(Constant), value(DBL_MAX), priority(-1),
        function(nullptr), position(0) {
  }

  Lexem(const std::string& lexem_name, TypeLexem lexem_type,
        double lexem_value = DBL_MAX, int lexem_priority = -1,
        double (*lexem_function)(double) = nullptr,
        size_t lexem_position = 0)
      : name(lexem_name), type(lexem_type), value(lexem_value),
        priority(lexem_priority), function(lexem_function),
        position(lexem_position) {
  }
};

// Functions are calculated by Taylor series (no <cmath>).
double my_sin(double x);
double my_cos(double x);
double my_tg(double x);
double my_ctg(double x);
double my_exp(double x);
double my_ln(double x);
double my_abs(double x);
double my_pow(double base, double exponent);

// String -> list of lexems (finite state machine).
// Throws std::invalid_argument with a description of the error.
List<Lexem> parse_lexems(const std::string& expression);

// Lexems -> reverse polish notation (with a stack).
// Checks the order of lexems, throws std::invalid_argument.
List<Lexem> build_rpn(const List<Lexem>& lexems,
                      const std::string& expression);

class Expression {
  std::string _text;
  List<Lexem> _lexems;
  List<Lexem> _rpn;
  std::vector<std::pair<std::string, double>> _variables;

 public:
  Expression();
  explicit Expression(const std::string& text);

  void set_expression(const std::string& text);
  const std::string& text() const;
  bool is_set() const;

  std::vector<std::string> variable_names() const;
  void set_variable(const std::string& name, double value);
  bool has_value(const std::string& name) const;
  double get_value(const std::string& name) const;

  double calculate() const;
  std::string rpn_string() const;
};

#endif  // LIB_CALCULATOR_CALCULATOR_H_
