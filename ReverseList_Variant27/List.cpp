#include "List.h"
#include <iostream>

// Добавление нового узла в конец списка.
void List::append(int value) {
    Node* node = new Node(value);
    if (head == nullptr)
        head = node;
    else
        tail->next = node;
    tail = node;
}

// Рекурсивное изменение направления связей.
List::Node* List::reverseLinks(Node* current, Node* previous) {
    if (current == nullptr)
        return previous;

    Node* next = current->next;
    current->next = previous;
    return reverseLinks(next, current);
}

// Замена головы и хвоста списка.
void List::reverse() {
    tail = head;
    head = reverseLinks(head, nullptr);
}

// Вывод всех узлов списка.
void List::print() const {
    const Node* current = head;
    while (current != nullptr) {
        std::cout << current->value << " -> ";
        current = current->next;
    }
    std::cout << "nullptr\n";
}

// Освобождение динамической памяти.
List::~List() {
    while (head != nullptr) {
        Node* node = head;
        head = head->next;
        delete node;
    }
}
