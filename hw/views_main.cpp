// What if our persistent list was adapted to the ranges-views library?
#include "list_views_adapter.hpp"
#include <ranges>
#include <print>
#include <algorithm>

int main() {
  auto list = viewable_list<int>{}.push_front(12).push_front(13).push_front(14);

  auto consumed_list = list
    | std::views::filter([](int n){ return n % 2 == 0; })
    | std::views::transform([](int n){ return n * 2; });

  for (int n : consumed_list) {
    std::print("({}) ", n);
  }
  std::print("\n");

  // There is no other need to use this that I just absolutely love this convoluted name
  auto [end_iter, sum] = std::ranges::fold_left_first_with_iter(list, std::plus{});
  std::println("Sum = {}", *sum);
}