#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <string>
#include <ctime>

// Abstract base class - demonstrates ABSTRACTION
class Task {
protected:
    std::string title;
    std::string description;
    std::string dueDate;
    bool completed;

public:
    Task(const std::string& title, const std::string& description, const std::string& dueDate)
        : title(title), description(description), dueDate(dueDate), completed(false) {}
    
    virtual ~Task() = default;
    
    // Pure virtual function - enforces abstraction
    virtual void display() const = 0;
    
    // Virtual function for polymorphism
    virtual int getPriority() const { return 0; }
    
    // Getters and setters - demonstrates ENCAPSULATION
    std::string getTitle() const { return title; }
    std::string getDescription() const { return description; }
    std::string getDueDate() const { return dueDate; }
    bool isCompleted() const { return completed; }
    
    void setCompleted(bool status) { completed = status; }
    void setTitle(const std::string& newTitle) { title = newTitle; }
    void setDescription(const std::string& newDesc) { description = newDesc; }
    void setDueDate(const std::string& newDate) { dueDate = newDate; }
    
    // Operator overloading for comparison
    bool operator==(const std::string& taskTitle) const {
        return title == taskTitle;
    }
};

// Simple Task class - demonstrates INHERITANCE
class SimpleTask : public Task {
public:
    SimpleTask(const std::string& title, const std::string& description, const std::string& dueDate)
        : Task(title, description, dueDate) {}
    
    // Runtime POLYMORPHISM - method overriding
    void display() const override {
        std::cout << "[SIMPLE] " << title << " | Due: " << dueDate 
                  << " | " << (completed ? "COMPLETED" : "PENDING");
        if (!description.empty()) {
            std::cout << " | Desc: " << description;
        }
        std::cout << std::endl;
    }
};

// Priority Task class - demonstrates INHERITANCE
class PriorityTask : public Task {
private:
    int priorityLevel; // 1=Low, 2=Medium, 3=High, 4=Critical

public:
    PriorityTask(const std::string& title, const std::string& description, 
                 const std::string& dueDate, int priority)
        : Task(title, description, dueDate), priorityLevel(priority) {}
    
    // Runtime POLYMORPHISM - method overriding
    void display() const override {
        std::string priorityStr;
        switch(priorityLevel) {
            case 1: priorityStr = "LOW"; break;
            case 2: priorityStr = "MEDIUM"; break;
            case 3: priorityStr = "HIGH"; break;
            case 4: priorityStr = "CRITICAL"; break;
            default: priorityStr = "UNKNOWN"; break;
        }
        
        std::cout << "[PRIORITY-" << priorityStr << "] " << title 
                  << " | Due: " << dueDate << " | " << (completed ? "COMPLETED" : "PENDING");
        if (!description.empty()) {
            std::cout << " | Desc: " << description;
        }
        std::cout << std::endl;
    }
    
    // Override getPriority for sorting
    int getPriority() const override {
        return priorityLevel;
    }
    
    int getPriorityLevel() const { return priorityLevel; }
    void setPriorityLevel(int priority) { priorityLevel = priority; }
};

#endif
