// Adapt the persistent list to the ranges-views library.

#pragma once

#include "persistent_list.hpp"

#include <iterator> // STL iterator values/types
#include <memory> // std::shared_ptr
#include <optional> // std::optional

// Adapter class that makes a const iterator available for STL:
template<typename T> struct viewable_list : List<T> {
  // I really don't like PascalCase, sorry
  using item_type = typename List<T>::Item;

  viewable_list() = default;
  viewable_list(const List<T>& list) : List<T>(list) {}
  viewable_list(List<T>&& list) : List<T>(std::move(list)) {}

  viewable_list push_front(T val) const {
    return viewable_list{List<T>::push_front(std::move(val))};
  }

  // My preferred interface for things like this:
  std::optional<viewable_list> pop_front() {
    if (List<T>::empty()) return std::nullopt;
    return List<T>::pop_front();  
  }

  std::optional<T> front() {
    if (List<T>::empty()) return std::nullopt;
    return List<T>::front();  
  }

  // Helper iterator for the adapter:
  class const_iterator {
    std::shared_ptr<const item_type> current;

  // STL facing API that needs to be implemented for interop:
  public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using reference = const T&;
    using pointer = const T*;
    using iterator_concept = std::forward_iterator_tag;
    using iterator_category = std::forward_iterator_tag;

    const_iterator() = default;
    explicit const_iterator(std::shared_ptr<const item_type> node)
      : current(std::move(node)) {}

    reference operator*() const { return current->val; }
    pointer operator->() const { return &current->val; }

    const_iterator& operator++() {
        current = current->next;
        return *this;
    }

    const_iterator operator++(int) {
        auto old = *this;
        ++*this;
        return old;
    }

    friend bool operator==(const const_iterator& a, const const_iterator& b) {
        return a.current == b.current;
    }
  };

  const_iterator begin() const { return const_iterator{this->head}; }
  const_iterator end() const { return {}; }
};