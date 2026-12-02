#include "hw_necessities.hpp"
#include <iostream> // std::cout

int main() {
  // { 14, 13, 12 }
  auto l1 = List<int>{}.push_front(12).push_front(13).push_front(14);

  std::cout << "The list is " << (l1.empty() ? "empty" : "not empty") << ".\n";
  print(l1);

  auto l2 = fmap<int>([](int i) { return 2 * i; }, l1);
  print(l2);

  auto l3 = filter(l1, [](int i) { return i % 2 == 0; });
  print(l3);

  int sum = 0;
  sum = foldl([](int i, int j) { return i + j; }, sum, l1);
  std::println("Sum = {}", sum);
}