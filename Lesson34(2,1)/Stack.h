#pragma once
#include <iostream>

template <typename T>
class Node
{
public:

    T data;
    Node<T>* next;
    Node(const T& d) : data(d), next(nullptr) {}

};

template <typename T>
class Stack
{
private:

    size_t limit;
    size_t size;
    Node<T>* head;

public:

    // DEFAULT CONSTRUCTOR
    Stack() : Stack(10) {}

    // PARAM CONSTRUCTOR
    Stack(size_t l) : limit(l), size(0), head(nullptr) {}

    // COPY CONSTRUCTOR
    Stack(const Stack& other) : limit(other.limit), size(other.size), head(nullptr)
    {
        if (other.head == nullptr) return;

        head = new Node<T>(other.head->data);
        Node<T>* curOther = other.head->next;
        Node<T>* curThis = head;

        while (curOther != nullptr)
        {
            curThis->next = new Node<T>(curOther->data);
            curThis = curThis->next;
            curOther = curOther->next;
        }
    }

    // MOVE CONSTRUCTOR
    Stack(Stack&& other) noexcept : limit(other.limit), size(other.size), head(other.head)
    {
        other.limit = 0;
        other.size = 0;
        other.head = nullptr;
    }

    // COPY ASSIGNMENT
    Stack& operator=(const Stack& other)
    {
        if (this == &other) return *this;

        clear();
        limit = other.limit;
        size = other.size;

        if (other.head == nullptr) return *this;

        head = new Node<T>(other.head->data);
        Node<T>* curOther = other.head->next;
        Node<T>* curThis = head;

        while (curOther != nullptr)
        {
            curThis->next = new Node<T>(curOther->data);
            curThis = curThis->next;
            curOther = curOther->next;
        }
        return *this;
    }

    // MOVE ASSIGNMENT
    Stack& operator=(Stack&& other) noexcept
    {
        if (this == &other) return *this;

        clear();
        limit = other.limit;
        size = other.size;
        head = other.head;

        other.limit = 0;
        other.size = 0;
        other.head = nullptr;

        return *this;
    }    

    // PUSH
    void push(const T& val)
    {
        if (size == limit)
        {
            limit++;
            cout << "\nLIMIT EXTEND +1!\n"
        }

        Node<T>* newEl = new Node<T>(val);
        newEl->next = head;
        head = newEl;
        size++;
    }

    // POP
    void pop()
    {
        if (head == nullptr) return;

        Node<T>* temp = head;
        head = head->next;
        delete temp;
        size--;
    }

    // TOP
    T& top() { return head->data; }

    // EMPTY
    bool isEmpty() const { return head == nullptr; }

    // SIZE
    size_t getSize() const { return size; }

    // CLEAR
    void clear() { while (head != nullptr) pop(); }

    // SHOW
    void show() const
    {
        std::cout << "TOP -> ";
        Node<T>* temp = head;

        while (temp != nullptr)
        {
            std::cout << temp->data << " -> ";
            temp = temp->next;
        }
        std::cout << "nullptr\n";
    }

    // DESTRUCTOR
    ~Stack() { clear(); }
};