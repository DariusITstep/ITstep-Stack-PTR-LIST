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

    // =========================
    // DEFAULT CONSTRUCTOR
    // =========================

    Stack() : Stack(10) {}

    // =========================
    // PARAM CONSTRUCTOR
    // =========================

    Stack(size_t l) : limit(l), size(0), head(nullptr) {}

    // =========================
    // COPY CONSTRUCTOR
    // =========================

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

    // =========================
    // MOVE CONSTRUCTOR
    // =========================

    Stack(Stack&& other) noexcept : limit(other.limit), size(other.size), head(other.head)
    {
        other.limit = 0;
        other.size = 0;
        other.head = nullptr;
    }

    // =========================
    // COPY ASSIGNMENT
    // =========================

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

    // =========================
    // MOVE ASSIGNMENT
    // =========================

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

    // =========================
    // PUSH
    // =========================

    void push(const T& val)
    {
        if (size == limit) limit++;

        Node<T>* newEl = new Node<T>(val);
        newEl->next = head;
        head = newEl;
        size++;
    }

    // =========================
    // POP
    // =========================

    void pop()
    {
        if (head == nullptr) return;
        Node<T>* temp = head;
        head = head->next;
        delete temp;
        size--;
    }

    // =========================
    // TOP
    // =========================

    T& top() { return head->data; }

    // =========================
    // EMPTY
    // =========================

    bool isEmpty() const { return head == nullptr; }

    // =========================
    // SIZE
    // =========================

    size_t getSize() const { return size; }

    // =========================
    // CLEAR
    // =========================

    void clear()
    {
        while (head != nullptr)
        {
            pop();
        }
    }

    // =========================
    // SHOW
    // =========================

    void show() const
    {
        std::cout << "TOP -> ";
        Node<T>* temp = head;
        while (temp != nullptr)
        {
            std::cout
                << temp->data
                << " -> ";

            temp = temp->next;
        }
        std::cout << "nullptr\n";
    }

    // =========================
    // CLONE
    // =========================

    Node<T>* clone() const
    {
        if (head == nullptr) return nullptr;

        Node<T>* newHead = new Node<T>(head->data);
        Node<T>* curOld = head->next;
        Node<T>* curNew = newHead;

        while (curOld != nullptr)
        {
            curNew->next = new Node<T>(curOld->data);
            curNew = curNew->next;
            curOld = curOld->next;
        }

        return newHead;
    }

    // =========================
    // OPERATOR +
    // =========================

    Node<T>* operator+(const Stack<T>& other)
    {
        Node<T>* newHead = nullptr;
        Node<T>* curNew = nullptr;
        Node<T>* curOld = head;

        // COPY FIRST STACK

        while (curOld != nullptr)
        {
            Node<T>* newNode =
                new Node<T>(curOld->data);

            if (newHead == nullptr)
            {
                newHead = newNode;
                curNew = newHead;
            }
            else
            {
                curNew->next = newNode;
                curNew = curNew->next;
            }

            curOld = curOld->next;
        }

        // COPY SECOND STACK

        curOld = other.head;

        while (curOld != nullptr)
        {
            Node<T>* newNode =
                new Node<T>(curOld->data);

            if (newHead == nullptr)
            {
                newHead = newNode;
                curNew = newHead;
            }
            else
            {
                curNew->next = newNode;
                curNew = curNew->next;
            }

            curOld = curOld->next;
        }

        return newHead;
    }

    // =========================
    // OPERATOR *
    // =========================

    Node<T>* operator*(const Stack<T>& other)
    {
        Node<T>* newHead = nullptr;
        Node<T>* curNew = nullptr;
        Node<T>* curFirst = head;

        while (curFirst != nullptr)
        {
            Node<T>* curSecond = other.head;

            while (curSecond != nullptr)
            {
                if (curFirst->data == curSecond->data)
                {
                    Node<T>* newNode = new Node<T>(curFirst->data);

                    if (newHead == nullptr)
                    {
                        newHead = newNode;
                        curNew = newHead;
                    }
                    else
                    {
                        curNew->next = newNode;
                        curNew = curNew->next;
                    }

                    break;
                }

                curSecond = curSecond->next;
            }

            curFirst = curFirst->next;
        }

        return newHead;
    }

    // =========================
    // DESTRUCTOR
    // =========================

    ~Stack()
    {
        clear();
    }
};