// Copyright 2026 Fomin Egor

#include "../lib_math_calc/calculator.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../lib_stack_on_mass/stack_on_mass.h"

// ------------------------- math functions ------------------------------

const double kPi = 3.14159265358979323846;
const double kLn2 = 0.69314718055994530942;
const double kSqrt2 = 1.41421356237309504880;
const double kEps = 1e-17;
const int kTerms = 200;

double my_abs(double x) {
  if (x < 0) {
    return -x;
  }
  return x;
}

// brings x to [-pi, pi]
static double reduce_angle(double x) {
  if (my_abs(x) > 1e6) {
    throw std::domain_error("argument of sin/cos is too big");
  }
  while (x > kPi) {
    x -= 2 * kPi;
  }
  while (x < -kPi) {
    x += 2 * kPi;
  }
  return x;
}

// sin x = x - x^3/3! + x^5/5! - ...
double my_sin(double x) {
  x = reduce_angle(x);
  double term = x;
  double sum = x;
  for (int n = 1; n < kTerms && my_abs(term) > kEps; n++) {
    term = term * (-x * x) / ((2.0 * n) * (2.0 * n + 1.0));
    sum += term;
  }
  return sum;
}

// cos x = 1 - x^2/2! + x^4/4! - ...
double my_cos(double x) {
  x = reduce_angle(x);
  double term = 1.0;
  double sum = 1.0;
  for (int n = 1; n < kTerms && my_abs(term) > kEps; n++) {
    term = term * (-x * x) / ((2.0 * n - 1.0) * (2.0 * n));
    sum += term;
  }
  return sum;
}

double my_tg(double x) {
  double c = my_cos(x);
  if (my_abs(c) < 1e-12) {
    throw std::domain_error("tg: cos(x) = 0");
  }
  return my_sin(x) / c;
}

double my_ctg(double x) {
  double s = my_sin(x);
  if (my_abs(s) < 1e-12) {
    throw std::domain_error("ctg: sin(x) = 0");
  }
  return my_cos(x) / s;
}

// exp x = 1 + x + x^2/2! + ...; a big x is divided by 2 several times
// and the result is squared the same number of times.
double my_exp(double x) {
  if (x > 709.0) {
    throw std::overflow_error("exp: the result is too big");
  }
  if (x < -745.0) {
    return 0.0;
  }
  int halvings = 0;
  while (my_abs(x) > 0.5) {
    x = x / 2.0;
    halvings++;
  }
  double term = 1.0;
  double sum = 1.0;
  for (int n = 1; n < kTerms && my_abs(term) > kEps; n++) {
    term = term * x / n;
    sum += term;
  }
  for (int i = 0; i < halvings; i++) {
    sum = sum * sum;
  }
  return sum;
}

// ln x = 2 * (z + z^3/3 + z^5/5 + ...), z = (x - 1) / (x + 1);
// x is brought to [1/sqrt2, sqrt2) by multiplying/dividing by 2.
double my_ln(double x) {
  if (x <= 0.0) {
    throw std::domain_error("ln: x must be positive");
  }
  int power = 0;
  while (x >= kSqrt2) {
    x = x / 2.0;
    power++;
  }
  while (x < 1.0 / kSqrt2) {
    x = x * 2.0;
    power--;
  }
  double z = (x - 1.0) / (x + 1.0);
  double term = z;
  double sum = z;
  for (int n = 1; n < kTerms && my_abs(term) > kEps; n++) {
    term = term * z * z;
    sum += term / (2.0 * n + 1.0);
  }
  return 2.0 * sum + power * kLn2;
}

double my_pow(double base, double exponent) {
  int n = 0;
  bool is_integer = false;
  if (exponent >= -1000 && exponent <= 1000) {
    n = static_cast<int>(exponent);
    is_integer = (n == exponent);
  }
  if (is_integer) {
    if (n < 0 && base == 0.0) {
      throw std::domain_error("zero in a negative power");
    }
    double result = 1.0;
    for (int i = 0; i < (n < 0 ? -n : n); i++) {
      result = result * base;
    }
    if (n < 0) {
      return 1.0 / result;
    }
    return result;
  }
  if (base < 0.0) {
    throw std::domain_error("negative base with a fractional exponent");
  }
  if (base == 0.0) {
    if (exponent > 0.0) {
      return 0.0;
    }
    throw std::domain_error("zero in a negative power");
  }
  return my_exp(exponent * my_ln(base));
}

// ------------------------------ errors ---------------------------------

// The expression, a caret under the wrong symbol and the description.
static std::string error_text(const std::string& function_name,
                              const std::string& expression, size_t position,
                              const std::string& description) {
  const std::string prefix = "Input expression: ";
  std::string text = prefix + expression + "\n";
  text += std::string(prefix.size() + position, ' ') + "^\n";
  text += "Error in function '" + function_name + "' at " +
          std::to_string(position + 1) + " symbol: " + description;
  return text;
}

// ------------------------------- parser --------------------------------

static bool is_digit(char c) {
  return c >= '0' && c <= '9';
}

static bool is_lower(char c) {
  return c >= 'a' && c <= 'z';
}

static bool is_letter(char c) {
  return is_lower(c) || (c >= 'A' && c <= 'Z');
}

static void add_lexem(List<Lexem>* lexems, const std::string& name,
                      TypeLexem type, double value, int priority,
                      double (*function)(double), size_t position) {
  lexems->push_back(Lexem(name, type, value, priority, function, position));
}

// true if the last lexem is an operand: a number, a variable or ')'
static bool operand_before(List<Lexem>* lexems) {
  if (lexems->empty()) {
    return false;
  }
  TypeLexem type = lexems->back().type;
  return type == Constant || type == Variable || type == ClosedBrecket;
}

// states of the finite state machine
const int kStart = 0;       // between lexems
const int kInteger = 1;     // digits before the dot
const int kDot = 2;         // after the dot, a digit is expected
const int kFraction = 3;    // digits after the dot
const int kWord = 4;        // letters: a variable or a function
const int kUnderscore = 5;  // after "x_", a digit is expected
const int kIndex = 6;       // digits of the index: x_12

List<Lexem> parse_lexems(const std::string& expression) {
  const std::string who = "parse_lexems()";
  List<Lexem> lexems;
  int state = kStart;
  std::string buffer;
  size_t start = 0;
  size_t i = 0;

  while (i <= expression.size()) {
    bool at_end = (i == expression.size());
    char c = '\0';
    if (!at_end) {
      c = expression[i];
    }

    if (state == kStart) {
      if (at_end || c == ' ' || c == '\t') {
        i++;
      } else if (is_digit(c)) {
        buffer = std::string(1, c);
        start = i;
        state = kInteger;
        i++;
      } else if (is_letter(c)) {
        buffer = std::string(1, c);
        start = i;
        state = kWord;
        i++;
      } else if (c == '(') {
        add_lexem(&lexems, "(", OpenBrecket, DBL_MAX, -1, nullptr, i);
        i++;
      } else if (c == ')') {
        add_lexem(&lexems, ")", ClosedBrecket, DBL_MAX, -1, nullptr, i);
        i++;
      } else if (c == '+') {
        add_lexem(&lexems, "+", Operator, DBL_MAX, kPriorityAddSub, nullptr,
                  i);
        i++;
      } else if (c == '-') {
        if (operand_before(&lexems)) {
          add_lexem(&lexems, "-", Operator, DBL_MAX, kPriorityAddSub,
                    nullptr, i);
        } else {
          add_lexem(&lexems, "-", UnOperator, DBL_MAX, kPriorityUnary,
                    nullptr, i);
        }
        i++;
      } else if (c == '*' || c == '/') {
        add_lexem(&lexems, std::string(1, c), Operator, DBL_MAX,
                  kPriorityMulDiv, nullptr, i);
        i++;
      } else if (c == '^') {
        add_lexem(&lexems, "^", Operator, DBL_MAX, kPriorityPow, nullptr, i);
        i++;
      } else if (c == '|') {
        // |...| is the same as abs(...)
        if (operand_before(&lexems)) {
          add_lexem(&lexems, "|", ClosedBrecket, DBL_MAX, -1, nullptr, i);
        } else {
          add_lexem(&lexems, "abs", Function, DBL_MAX, kPriorityFunction,
                    my_abs, i);
          add_lexem(&lexems, "|", OpenBrecket, DBL_MAX, -1, nullptr, i);
        }
        i++;
      } else if (c == '.') {
        throw std::invalid_argument(error_text(
            who, expression, i, "a number can not start with a dot"));
      } else {
        throw std::invalid_argument(error_text(
            who, expression, i, "invalid symbol '" + std::string(1, c) +
                                    "'"));
      }
    } else if (state == kInteger) {
      if (!at_end && is_digit(c)) {
        buffer += c;
        i++;
      } else if (!at_end && c == '.') {
        buffer += c;
        state = kDot;
        i++;
      } else {
        add_lexem(&lexems, buffer, Constant, std::stod(buffer), -1, nullptr,
                  start);
        state = kStart;  // this symbol is processed again
      }
    } else if (state == kDot) {
      if (!at_end && is_digit(c)) {
        buffer += c;
        state = kFraction;
        i++;
      } else {
        throw std::invalid_argument(error_text(
            who, expression, i, "a digit is expected after the dot"));
      }
    } else if (state == kFraction) {
      if (!at_end && is_digit(c)) {
        buffer += c;
        i++;
      } else if (!at_end && c == '.') {
        throw std::invalid_argument(error_text(
            who, expression, i, "a number can not have two dots"));
      } else {
        add_lexem(&lexems, buffer, Constant, std::stod(buffer), -1, nullptr,
                  start);
        state = kStart;
      }
    } else if (state == kWord) {
      if (!at_end && is_letter(c)) {
        buffer += c;
        i++;
      } else if (!at_end && is_digit(c)) {
        throw std::invalid_argument(error_text(
            who, expression, i, "wrong name '" + buffer + c + "'"));
      } else if (buffer.size() == 1 && is_lower(buffer[0])) {
        if (!at_end && c == '_') {
          buffer += c;
          state = kUnderscore;
          i++;
        } else {
          add_lexem(&lexems, buffer, Variable, DBL_MAX, -1, nullptr, start);
          state = kStart;
        }
      } else {
        double (*function)(double) = nullptr;
        if (buffer == "sin") {
          function = my_sin;
        } else if (buffer == "cos") {
          function = my_cos;
        } else if (buffer == "tg") {
          function = my_tg;
        } else if (buffer == "ctg") {
          function = my_ctg;
        } else if (buffer == "ln") {
          function = my_ln;
        } else if (buffer == "exp") {
          function = my_exp;
        } else if (buffer == "abs") {
          function = my_abs;
        } else {
          throw std::invalid_argument(error_text(
              who, expression, start,
              "unknown function or variable '" + buffer + "'"));
        }
        add_lexem(&lexems, buffer, Function, DBL_MAX, kPriorityFunction,
                  function, start);
        state = kStart;
      }
    } else if (state == kUnderscore) {
      if (!at_end && is_digit(c)) {
        buffer += c;
        state = kIndex;
        i++;
      } else {
        throw std::invalid_argument(error_text(
            who, expression, i, "a digit is expected after '_'"));
      }
    } else {  // kIndex
      if (!at_end && is_digit(c)) {
        buffer += c;
        i++;
      } else {
        add_lexem(&lexems, buffer, Variable, DBL_MAX, -1, nullptr, start);
        state = kStart;
      }
    }
  }

  if (lexems.empty()) {
    throw std::invalid_argument(error_text(who, expression, 0,
                                           "the expression is empty"));
  }
  return lexems;
}

// -------------------------------- RPN ----------------------------------

static bool ends_operand(TypeLexem type) {
  return type == Constant || type == Variable || type == ClosedBrecket;
}

// Returns "" if the lexem "cur" can follow "prev", otherwise the error.
static std::string check_order(bool has_prev, const Lexem& prev,
                               const Lexem& cur) {
  if (has_prev && prev.type == Function) {
    if (cur.type != OpenBrecket) {
      return "function '" + prev.name + "' must be followed by '('";
    }
    return "";
  }
  if (has_prev && ends_operand(prev.type)) {
    if (cur.type != Operator && cur.type != ClosedBrecket) {
      return "an operator is expected before '" + cur.name + "'";
    }
    return "";
  }
  // here: the start, an operator, a unary minus or '('
  if (cur.type == Operator) {
    if (has_prev && prev.type != OpenBrecket) {
      return "two operators in a row: '" + prev.name + "' and '" + cur.name +
             "'";
    }
    return "operator '" + cur.name + "' has no left operand";
  }
  if (cur.type == ClosedBrecket) {
    if (has_prev && prev.type == OpenBrecket) {
      return "empty brackets";
    }
    return "an operand is expected before ')'";
  }
  return "";
}

List<Lexem> build_rpn(const List<Lexem>& lexems,
                      const std::string& expression) {
  const std::string who = "build_rpn()";
  List<Lexem> output;
  StackOnMass<Lexem> stack(lexems.size() + 1);
  Lexem previous;
  bool has_previous = false;

  for (List<Lexem>::iterator it = lexems.begin(); it != lexems.end(); ++it) {
    Lexem cur = *it;
    std::string error = check_order(has_previous, previous, cur);
    if (error != "") {
      throw std::invalid_argument(
          error_text(who, expression, cur.position, error));
    }

    if (cur.type == Constant || cur.type == Variable) {
      output.push_back(cur);
    } else if (cur.type == Function || cur.type == OpenBrecket ||
               cur.type == UnOperator) {
      stack.push(cur);
    } else if (cur.type == Operator) {
      // move operators with a bigger (or equal) priority to the output;
      // '^' is right associative, so equal priorities stay in the stack
      while (!stack.is_empty()) {
        Lexem top = stack.top();
        if (top.type == OpenBrecket) {
          break;
        }
        if (top.priority > cur.priority ||
            (top.priority == cur.priority && cur.name != "^")) {
          output.push_back(stack.pop());
        } else {
          break;
        }
      }
      stack.push(cur);
    } else {  // ClosedBrecket
      while (!stack.is_empty() && stack.top().type != OpenBrecket) {
        output.push_back(stack.pop());
      }
      if (stack.is_empty()) {
        throw std::invalid_argument(error_text(
            who, expression, cur.position, "')' without '('"));
      }
      stack.pop();  // remove '('
      if (!stack.is_empty() && stack.top().type == Function) {
        output.push_back(stack.pop());
      }
    }
    previous = cur;
    has_previous = true;
  }

  if (has_previous && (previous.type == Operator ||
                       previous.type == UnOperator)) {
    throw std::invalid_argument(error_text(
        who, expression, previous.position,
        "the expression can not end with '" + previous.name + "'"));
  }
  if (has_previous && previous.type == Function) {
    throw std::invalid_argument(error_text(
        who, expression, previous.position,
        "function '" + previous.name + "' has no argument"));
  }
  while (!stack.is_empty()) {
    Lexem top = stack.pop();
    if (top.type == OpenBrecket) {
      throw std::invalid_argument(
          error_text(who, expression, top.position, "'(' without ')'"));
    }
    output.push_back(top);
  }
  return output;
}

// ----------------------------- Expression ------------------------------

Expression::Expression() : _text(""), _lexems(), _rpn(), _variables() {
}

Expression::Expression(const std::string& text)
    : _text(""), _lexems(), _rpn(), _variables() {
  set_expression(text);
}

// If the text is wrong, an exception is thrown and nothing is changed.
void Expression::set_expression(const std::string& text) {
  List<Lexem> lexems = parse_lexems(text);
  List<Lexem> rpn = build_rpn(lexems, text);
  _text = text;
  _lexems = lexems;
  _rpn = rpn;
  _variables.clear();
}

const std::string& Expression::text() const {
  return _text;
}

bool Expression::is_set() const {
  return !_rpn.empty();
}

// names of the variables in the order of the first appearance
std::vector<std::string> Expression::variable_names() const {
  std::vector<std::string> names;
  for (List<Lexem>::iterator it = _lexems.begin(); it != _lexems.end();
       ++it) {
    if (it->type != Variable) {
      continue;
    }
    bool known = false;
    for (size_t i = 0; i < names.size(); i++) {
      if (names[i] == it->name) {
        known = true;
      }
    }
    if (!known) {
      names.push_back(it->name);
    }
  }
  return names;
}

void Expression::set_variable(const std::string& name, double value) {
  for (size_t i = 0; i < _variables.size(); i++) {
    if (_variables[i].first == name) {
      _variables[i].second = value;
      return;
    }
  }
  _variables.push_back(std::make_pair(name, value));
}

bool Expression::has_value(const std::string& name) const {
  for (size_t i = 0; i < _variables.size(); i++) {
    if (_variables[i].first == name) {
      return true;
    }
  }
  return false;
}

double Expression::get_value(const std::string& name) const {
  for (size_t i = 0; i < _variables.size(); i++) {
    if (_variables[i].first == name) {
      return _variables[i].second;
    }
  }
  throw std::invalid_argument("Variable '" + name + "' has no value");
}

// Calculation by the RPN: numbers go to the stack, an operator takes
// its operands from the stack and puts the result back.
double Expression::calculate() const {
  if (!is_set()) {
    throw std::invalid_argument("The expression is not set");
  }
  StackOnMass<double> stack(_rpn.size() + 1);
  for (List<Lexem>::iterator it = _rpn.begin(); it != _rpn.end(); ++it) {
    Lexem lex = *it;
    if (lex.type == Constant) {
      stack.push(lex.value);
    } else if (lex.type == Variable) {
      stack.push(get_value(lex.name));
    } else if (lex.type == UnOperator) {
      double a = stack.pop();
      stack.push(-a);
    } else if (lex.type == Function) {
      double a = stack.pop();
      stack.push(lex.function(a));
    } else {  // Operator
      double b = stack.pop();
      double a = stack.pop();
      if (lex.name == "+") {
        stack.push(a + b);
      } else if (lex.name == "-") {
        stack.push(a - b);
      } else if (lex.name == "*") {
        stack.push(a * b);
      } else if (lex.name == "/") {
        if (b == 0.0) {
          throw std::domain_error("Division by zero");
        }
        stack.push(a / b);
      } else {  // "^"
        stack.push(my_pow(a, b));
      }
    }
  }
  return stack.pop();
}

// The RPN as a string, for example "3 4 2 * +". Unary minus is "u-".
std::string Expression::rpn_string() const {
  std::string result = "";
  for (List<Lexem>::iterator it = _rpn.begin(); it != _rpn.end(); ++it) {
    if (result != "") {
      result += " ";
    }
    if (it->type == UnOperator) {
      result += "u-";
    } else {
      result += it->name;
    }
  }
  return result;
}
