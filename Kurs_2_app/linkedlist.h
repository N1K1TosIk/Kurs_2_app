#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#pragma once

#include <cstddef>
#include <stdexcept>

template<typename T>
class LinkedList
{
    struct Node {
        T data;
        Node *next;
        Node *prev;
        explicit Node(const T &d) : data(d), next(nullptr), prev(nullptr) {}
    };

    Node *m_head = nullptr;
    Node *m_tail = nullptr;
    std::size_t m_size = 0;

public:
    LinkedList() = default;

    LinkedList(const LinkedList &other) { *this = other; }

    LinkedList &operator=(const LinkedList &other)
    {
        if (this == &other) return *this;
        clear();
        for (Node *cur = other.m_head; cur; cur = cur->next)
            append(cur->data);
        return *this;
    }

    LinkedList(LinkedList &&other) noexcept
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size)
    {
        other.m_head = other.m_tail = nullptr;
        other.m_size = 0;
    }

    LinkedList &operator=(LinkedList &&other) noexcept
    {
        if (this == &other) return *this;
        clear();
        m_head = other.m_head;
        m_tail = other.m_tail;
        m_size = other.m_size;
        other.m_head = other.m_tail = nullptr;
        other.m_size = 0;
        return *this;
    }

    ~LinkedList() { clear(); }

    // Добавление элемента в конец списка
    void push_back(const T &value)
    {
        Node *n = new Node(value);
        if (!m_head) {
            m_head = m_tail = n;
        } else {
            n->prev = m_tail;
            m_tail->next = n;
            m_tail = n;
        }
        ++m_size;
    }

    std::size_t size() const { return m_size; }
    bool isEmpty() const { return m_size == 0; }

    // Доступ к элементу по индексу
    T &at(std::size_t index)
    {
        if (index >= m_size) throw std::out_of_range("LinkedList::at: index out of range");
        Node *cur = m_head;
        for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    const T &at(std::size_t index) const
    {
        if (index >= m_size) throw std::out_of_range("LinkedList::at: index out of range");
        Node *cur = m_head;
        for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    // Установка элемента по индексу
    void setAt(std::size_t index, const T &value)
    {
        if (index >= m_size) throw std::out_of_range("LinkedList::setAt: index out of range");
        Node *cur = m_head;
        for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        cur->data = value;
    }

    // Очистка списка
    void clear()
    {
        Node *cur = m_head;
        while (cur) {
            Node *tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        m_head = m_tail = nullptr;
        m_size = 0;
    }

    class iterator
    {
        Node *m_ptr;
    public:
        explicit iterator(Node *p) : m_ptr(p) {}
        bool operator!=(const iterator &other) const { return m_ptr != other.m_ptr; }
        iterator &operator++() { if (m_ptr) m_ptr = m_ptr->next; return *this; }
        T &operator*() const { return m_ptr->data; }
    };

    class const_iterator
    {
        Node *m_ptr;
    public:
        explicit const_iterator(Node *p) : m_ptr(p) {}
        bool operator!=(const const_iterator &other) const { return m_ptr != other.m_ptr; }
        const_iterator &operator++() { if (m_ptr) m_ptr = m_ptr->next; return *this; }
        const T &operator*() const { return m_ptr->data; }
    };

    iterator begin() { return iterator(m_head); }
    iterator end()   { return iterator(nullptr); }

    const_iterator begin() const { return const_iterator(m_head); }
    const_iterator end()   const { return const_iterator(nullptr); }
};

#endif
