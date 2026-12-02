# Functional C++

This is my Functional C++ class's solution repo, with half part funsies, and half part homework.

## Homework

- Homework main tasks:
  - HW `List<T>` implementation: [./hw/persistent_list.hpp](./hw/persistent_list.hpp)
  - HW tasks that extend on the list: [./hw/hw_necessities.hpp](./hw/hw_necessities.hpp)
  - HW "simple" main: [./hw/hw_main.cpp](./hw/hw_main.cpp)

This way the homework takes the handout's shape:

```cpp
int main() {
  auto l1 = List<int>{}.push_front(12).push_front(13).push_front(14);

  std::cout << "The list is " << (l1.empty() ? "empty" : "not empty") << ".\n";
  // >_ The list is not empty.
  print(l1); // >_ (14) (13) (12)

  auto l2 = fmap<int>([](int i) { return 2 * i; }, l1);
  print(l2); // >_ (28) (26) (24)

  auto l3 = filter(l1, [](int i) { return i % 2 == 0; });
  print(l3); // >_ (14) (12)

  int sum = 0;
  sum = foldl([](int i, int j) { return i + j; }, sum, l1);
  std::println("Sum = {}", sum); // >_ Sum = 39
}
```

- HW "extensions" (C++23 support required, eg. g++ 14.2.0):
  - HW list STL ranges-views adapter: [./hw/list_views_adapter.hpp](./hw/list_views_adapter.hpp)
  - Adapted list usage: [./hw/views_main.cpp](./hw/views_main.cpp)

This makes the `List<T>` usable through the adapter class with STL algorithms:

```cpp
int main() {
  auto list = viewable_list<int>{}.push_front(12).push_front(13).push_front(14);

  auto consumed_list = list
    | std::views::filter([](int n){ return n % 2 == 0; })
    | std::views::transform([](int n){ return n * 2; });

  for (int n : consumed_list) {
    std::print("({}) ", n); // >_ (28) (24)
  }
  std::print("\n");

  auto [end_iter, sum] = std::ranges::fold_left_first_with_iter(list, std::plus{});
  std::println("Sum = {}", *sum); // >_ Sum = 39
}
```

## Lambda claculus sytanx implementation for C++

Fun project from the beginning of the semester to imeplemnt lambda calculus syntax with macros

- [./lambdacpp/lambda_macros.hpp](./lambdacpp/lambda_macros.hpp)
- [./lambdacpp/lambda_combinators.hpp](./lambdacpp/lambda_combinators.hpp)
- [./lambdacpp/lambda_macros_example.cpp](./lambdacpp/lambda_macros_example.cpp)

The macro defined syntax can be natively used in C++ code:

```cpp
auto main() -> int
{
  constexpr auto TRUE = λ(x, λ(y, x));
  constexpr auto FALSE = λ(x, y, y);

  constexpr auto PAIR = λ(x, y, z, z(x)(y));
  constexpr auto FIRST = λ(x, x(TRUE));
  constexpr auto SECOND = λ(x, x(FALSE));

  constexpr auto p = PAIR(2)(3);
  static_assert(FIRST(p) == 2);
  static_assert(SECOND(p) == 3);

  constexpr auto CONS = λ(x, y, PAIR(FALSE)(PAIR(x)(y)));
  constexpr auto NIL = PAIR(TRUE)(TRUE);
  constexpr auto HEAD = λ(x, FIRST(SECOND(x)));
  constexpr auto TAIL = λ(x, SECOND(SECOND(x)));

  constexpr int E1 = 1, E2 = 2, E3 = 3;

  constexpr auto Ep = CONS(E1)(NIL);
  constexpr auto Epp = CONS(E2)(Ep);
  constexpr auto Eppp = CONS(E3)(Epp);

  static_assert(HEAD(Eppp) == E3);
  static_assert(HEAD(TAIL(Eppp)) == E2);
  static_assert(HEAD(TAIL(TAIL(Eppp))) == E1);
  static_assert(HEAD(Ep) == E1);

  constexpr auto FACT = Y<int>(λ(f, λ(n, n == 0 ? 1 : n * f(n - 1))));

  static_assert(FACT(5) == 120);

  constexpr auto C = λ(x, x > 30);
  constexpr auto F = λ(x, x > 90);

  constexpr auto Celsius = λ(p, q, r, q(p));
  constexpr auto Fahrenheit = λ(p, q, r, r(p));

  constexpr auto w = λ(t, t(C)(F));

  static_assert(w(Celsius(20)) == false);
  static_assert(w(Celsius(40)) == true);
  static_assert(w(Fahrenheit(80)) == false);
  static_assert(w(Fahrenheit(100)) == true);
}
// Compiles without warnings or errors (g++ 13.3.0 & g++ 14.2.0)
```
