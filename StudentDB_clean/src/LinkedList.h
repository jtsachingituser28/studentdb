#pragma once
#include <iostream>
#include "Student.h"

using namespace std;

// ─────────────────────────────────────────────
//  Node for Linked List
// ─────────────────────────────────────────────
struct Node {
    Student* data;   // pointer to Student (raw pointer, manual memory)
    Node*    next;

    Node(Student* s) : data(s), next(nullptr) {}
};

// ─────────────────────────────────────────────
//  Singly Linked List of Students
//  Demonstrates: pointers, memory management,
//  linked list data structure
// ─────────────────────────────────────────────
class LinkedList {
private:
    Node* head;
    int   size;

public:
    // Constructor
    LinkedList() : head(nullptr), size(0) {}

    // Destructor — free all heap-allocated nodes & students
    ~LinkedList() {
        clear();
    }

    // Insert at tail
    void insertTail(Student* s) {
        Node* newNode = new Node(s);   // heap allocation
        if (!head) {
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next) curr = curr->next;
            curr->next = newNode;
        }
        size++;
    }

    // Insert at head
    void insertHead(Student* s) {
        Node* newNode = new Node(s);
        newNode->next = head;
        head = newNode;
        size++;
    }

    // Delete by student ID
    bool deleteById(int id) {
        if (!head) return false;

        // If head node matches
        if (head->data->id == id) {
            Node* temp = head;
            head = head->next;
            delete temp->data;
            delete temp;
            size--;
            return true;
        }

        Node* prev = head;
        Node* curr = head->next;
        while (curr) {
            if (curr->data->id == id) {
                prev->next = curr->next;
                delete curr->data;
                delete curr;
                size--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    // Search by ID — returns pointer or nullptr
    Student* searchById(int id) const {
        Node* curr = head;
        while (curr) {
            if (curr->data->id == id) return curr->data;
            curr = curr->next;
        }
        return nullptr;
    }

    // Display all nodes
    void displayAll() const {
        if (!head) {
            cout << "  (Linked list is empty)\n";
            return;
        }
        Node* curr = head;
        int idx = 1;
        while (curr) {
            cout << "  [" << idx++ << "] ";
            curr->data->display();
            curr = curr->next;
        }
    }

    // Get size
    int getSize() const { return size; }

    // Check empty
    bool isEmpty() const { return head == nullptr; }

    // Clear all nodes (free memory)
    void clear() {
        Node* curr = head;
        while (curr) {
            Node* next = curr->next;
            delete curr->data;
            delete curr;
            curr = next;
        }
        head = nullptr;
        size = 0;
    }

    // Get head pointer (for traversal)
    Node* getHead() const { return head; }
};
