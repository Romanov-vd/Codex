#pragma once

class List {
private:
    struct Node {
        int value;
        Node* next;
        explicit Node(int number) : value(number), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;

    static Node* reverseLinks(Node* current, Node* previous);

public:
    List() = default;
    ~List();
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    void append(int value);
    void reverse();
    void print() const;
};
