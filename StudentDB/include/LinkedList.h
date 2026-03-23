#pragma once
#include "Student.h"
#include <iostream>

// ─────────────────────────────────────────────
//  Singly Linked List node
// ─────────────────────────────────────────────
struct Node {
    Student  data;
    Node*    next;
    explicit Node(const Student& s) : data(s), next(nullptr) {}
};

// ─────────────────────────────────────────────
//  LinkedList — used for recent-activity log
// ─────────────────────────────────────────────
class LinkedList {
private:
    Node* head;
    int   size;

public:
    LinkedList();
    ~LinkedList();

    void    pushFront(const Student& s);   // insert at head
    void    pushBack(const Student& s);    // insert at tail
    void    removeFront();
    bool    isEmpty()  const;
    int     getSize()  const;
    void    display()  const;
    Node*   getHead()  const;

    // Prevent copy (owns raw pointers)
    LinkedList(const LinkedList&)            = delete;
    LinkedList& operator=(const LinkedList&) = delete;
};
