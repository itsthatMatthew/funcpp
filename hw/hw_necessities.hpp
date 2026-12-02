// All the tasks written in the HW's text.

#pragma once

#include "persistent_list.hpp"
#include <print> // std::print

template<typename T, typename F>
auto fmap(F f, List<T> lst) {
    static_assert(std::is_invocable<F, T>::value, "Cannot call F with T.");

    using R = typename std::invoke_result<F, T>::type;

    if (lst.empty())
        return List<R>{};

    return List<R>{f(lst.front()), fmap(std::move(f), lst.pop_front())};
}

template<typename T, class P>
auto filter(List<T> lst, P p) {
    if (lst.empty())
        return List<T>{};

    if (p(lst.front()))
        return List<T>{ lst.front(), filter(lst.pop_front(), std::move(p)) };
    else
        return filter(lst.pop_front(), std::move(p));
}

template<typename T, class F>
void for_each(List<T> lst, F f) {
    if (lst.empty())
        return;
    f(lst.front());
    for_each(lst.pop_front(), std::move(f));
}

template<typename T>
void print(List<T> lst) {
    for_each(std::move(lst), [](T val) { std::print("({}) ", val); });
    std::print("\n");
}

template<typename T, typename A, typename F>
A foldr(F f, A acc, List<T> lst) {
    if (lst.empty())
        return acc;
    return f(lst.front(), foldr(f, acc, lst.pop_front()));
}

template<typename T, typename A, typename F>
A foldl(F f, A acc, List<T> lst) {
    if (lst.empty())
        return acc;
    return foldl(f, f(acc, lst.front()), lst.pop_front());
}
