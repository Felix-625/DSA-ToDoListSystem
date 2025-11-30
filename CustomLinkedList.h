#ifndef CUSTOMLINKEDLIST_H
#define CUSTOMLINKEDLIST_H

#include <iostream>
#include <string>

class Task;  // Forward declaration

class CustomLinkedList {
private:
    struct Node {
        Task* data;
        Node* next;
        Node(Task* value) : data(value), next(NULL) {}  // Changed nullptr to NULL
    };
    
    Node* head;
    int size;

public:
    // === CONSTRUCTORS & DESTRUCTOR ===
    CustomLinkedList();                            // Default constructor
    CustomLinkedList(const CustomLinkedList& other); // Copy constructor
    ~CustomLinkedList();                           // Destructor
    
    // === BASIC CONTAINER OPERATIONS ===
    void insert(Task* value);                      // Add element
    bool removeByTitle(const std::string& title);  // Remove by value
    void clear();                                  // Clear all elements
    int getSize() const;                           // Get size
    bool isEmpty() const;                          // Check if empty
    
    // === ELEMENT ACCESS ===
    Task* getAt(int index);                        // Access by index
    Task* front() const;                           // Get first element
    Task* back() const;                            // Get last element
    Task* searchByTitle(const std::string& title) const; // Search
    
    // === ALGORITHMS ===
    void bubbleSort();                             // Sorting algorithm
    void reverse();                                // Reverse the list
    void display() const;                          // Traversal algorithm

private:
    // Helper methods
    Node* copyList(Node* otherHead) const;         // For copy constructor
};

// Implementation of CustomLinkedList
CustomLinkedList::CustomLinkedList() : head(NULL), size(0) {}  

// Copy constructor - demonstrates deep copy
CustomLinkedList::CustomLinkedList(const CustomLinkedList& other) : head(NULL), size(0) {
    head = copyList(other.head);
    size = other.size;
}

// Destructor
CustomLinkedList::~CustomLinkedList() {
    clear();
}

// Deep copy helper
CustomLinkedList::Node* CustomLinkedList::copyList(Node* otherHead) const {
    if (otherHead == NULL) return NULL;  
    
    Node* newHead = new Node(otherHead->data);  // Note: shallow copy of Task*
    Node* current = newHead;
    Node* otherCurrent = otherHead->next;
    
    while (otherCurrent != NULL) {  
        current->next = new Node(otherCurrent->data);
        current = current->next;
        otherCurrent = otherCurrent->next;
    }
    
    return newHead;
}

// Insert at the end
void CustomLinkedList::insert(Task* value) {
    Node* newNode = new Node(value);
    
    if (head == NULL) {  
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL) {  
            temp = temp->next;
        }
        temp->next = newNode;
    }
    size++;
}

// Remove by title
bool CustomLinkedList::removeByTitle(const std::string& title) {
    if (head == NULL) return false;  
    
    // Check if head needs to be removed
    if (head->data != NULL && head->data->getTitle() == title) {  
        Node* temp = head;
        head = head->next;
        delete temp;
        size--;
        return true;
    }
    
    // Search for the node to remove
    Node* current = head;
    while (current->next != NULL) {  
        if (current->next->data != NULL && current->next->data->getTitle() == title) {  
            Node* temp = current->next;
            current->next = current->next->next;
            delete temp;
            size--;
            return true;
        }
        current = current->next;
    }
    
    return false;
}

// Clear all elements
void CustomLinkedList::clear() {
    while (head != NULL) {  
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    size = 0;
}

// Get size
int CustomLinkedList::getSize() const {
    return size;
}

// Check if empty
bool CustomLinkedList::isEmpty() const {
    return head == NULL; 
}

// Get element at index
Task* CustomLinkedList::getAt(int index) {
    if (index < 0 || index >= size) return NULL; 
    
    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

// Get first element
Task* CustomLinkedList::front() const {
    if (head == NULL) return NULL; 
    return head->data;
}

// Get last element
Task* CustomLinkedList::back() const {
    if (head == NULL) return NULL; 
    
    Node* current = head;
    while (current->next != NULL) {  
        current = current->next;
    }
    return current->data;
}

// Search by title
Task* CustomLinkedList::searchByTitle(const std::string& title) const {
    Node* current = head;
    while (current != NULL) {  
        if (current->data != NULL && current->data->getTitle() == title) {  
            return current->data;
        }
        current = current->next;
    }
    return NULL;  
}

// Bubble sort algorithm - sorts by priority (highest first)
void CustomLinkedList::bubbleSort() {
    if (head == NULL || head->next == NULL) return;  
    
    bool swapped;
    do {
        swapped = false;
        Node* current = head;
        Node* prev = NULL;  
        
        while (current->next != NULL) {  
            if (current->data != NULL && current->next->data != NULL) {  
                if (current->data->getPriority() < current->next->data->getPriority()) {
                    // Swap nodes
                    Node* nextNode = current->next;
                    current->next = nextNode->next;
                    nextNode->next = current;
                    
                    if (prev == NULL) {  
                        head = nextNode;
                    } else {
                        prev->next = nextNode;
                    }
                    
                    prev = nextNode;
                    swapped = true;
                } else {
                    prev = current;
                    current = current->next;
                }
            } else {
                prev = current;
                current = current->next;
            }
        }
    } while (swapped);
}

// Reverse the list
void CustomLinkedList::reverse() {
    if (head == NULL || head->next == NULL) return;  
    
    Node* prev = NULL;  
    Node* current = head;
    Node* next = NULL; 
    
    while (current != NULL) {  
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    
    head = prev;
}

// Display all elements (traversal algorithm)
void CustomLinkedList::display() const {
    if (isEmpty()) {
        std::cout << "No tasks available!" << std::endl;
        return;
    }
    
    Node* current = head;
    int position = 1;
    while (current != NULL) {  
        std::cout << position << ". ";
        if (current->data != NULL) { 
            current->data->display();
        } else {
            std::cout << "[NULL TASK]" << std::endl;
        }
        current = current->next;
        position++;
    }
}

#endif

