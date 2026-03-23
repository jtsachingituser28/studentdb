#include "../include/LinkedList.h"

// ── Constructor / Destructor ──────────────────────────────────────────────────
LinkedList::LinkedList() : head(nullptr), size(0) {}

LinkedList::~LinkedList() {
    Node* curr = head;
    while (curr) {
        Node* next = curr->next;
        delete curr;          // free heap memory explicitly
        curr = next;
    }
    head = nullptr;
}

// ── Insert at front ───────────────────────────────────────────────────────────
void LinkedList::pushFront(const Student& s) {
    Node* newNode = new Node(s);   // raw pointer — manual memory management
    newNode->next = head;
    head = newNode;
    ++size;
}

// ── Insert at back ────────────────────────────────────────────────────────────
void LinkedList::pushBack(const Student& s) {
    Node* newNode = new Node(s);
    if (!head) {
        head = newNode;
    } else {
        Node* curr = head;
        while (curr->next) curr = curr->next;
        curr->next = newNode;
    }
    ++size;
}

// ── Remove from front ─────────────────────────────────────────────────────────
void LinkedList::removeFront() {
    if (!head) return;
    Node* temp = head;
    head = head->next;
    delete temp;
    --size;
}

// ── Accessors ─────────────────────────────────────────────────────────────────
bool  LinkedList::isEmpty()  const { return head == nullptr; }
int   LinkedList::getSize()  const { return size;            }
Node* LinkedList::getHead()  const { return head;            }

// ── Display ───────────────────────────────────────────────────────────────────
void LinkedList::display() const {
    if (!head) {
        std::cout << "  (no recent activity)\n";
        return;
    }
    Node* curr = head;
    int   idx  = 1;
    while (curr) {
        std::cout << "  " << idx++ << ". [ID " << curr->data.getId()
                  << "] " << curr->data.getName()
                  << " — " << curr->data.getDepartment() << "\n";
        curr = curr->next;
    }
}
