// Minimal persistent list implementation, as per the homework.

#pragma once

#include <memory> // std::shared_ptr<T>, std::move
#include <cassert> // assert()

template<typename T>class List {
public:
    List() : head{ nullptr } {}
    List(T val, List tail)
        : head{ std::make_shared<Item>(std::move(val), tail.head) } {}

    bool empty() const { return head == nullptr; }

    T front() const {
        assert(!empty()
            && "The referenced list is empty, its front cannot be returned.");
        return head->val;
    }

    List<T> pop_front() const {
        assert(!empty()
            && "The referenced list is empty, its front cannot be returned.");
        return List<T>{ head->next };
    }

    List<T> push_front(T val) const {
        return List{ val, *this };
    }

protected: // protected necessary for my own expansion
    struct Item {
        T val;
        std::shared_ptr<const Item> next;
        Item(T v, const std::shared_ptr<const Item> &tail)
            : val{ std::move(v) }, next{ tail } {}
    };

    std::shared_ptr<const Item> head;

    // necessary private (or in this context protected) constructor for pop_front
    List(std::shared_ptr<const Item> explicit_head) : head{ explicit_head } {}
}; // class List<T>
