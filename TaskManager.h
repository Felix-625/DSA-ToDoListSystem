#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "Task.h"
#include "CustomLinkedList.h"
#include <iostream>
#include <string>

class TaskManager {
private:
    CustomLinkedList tasks;  // OUR CUSTOM CONTAINER!

public:
    TaskManager() {}
    
    ~TaskManager() {
        // Clean up allocated memory for tasks
        for (int i = 0; i < tasks.getSize(); i++) {
            Task* task = tasks.getAt(i);
            if (task != NULL) { 
                delete task;
            }
        }
    }
    
    void addSimpleTask(const std::string& title, const std::string& description, const std::string& dueDate) {
        Task* newTask = new SimpleTask(title, description, dueDate);
        tasks.insert(newTask);
        std::cout << "Simple task added successfully!" << std::endl;
    }
    
    void addPriorityTask(const std::string& title, const std::string& description, 
                        const std::string& dueDate, int priority) {
        if (priority < 1 || priority > 4) {
            std::cout << "Invalid priority! Use 1-4 (1=Low, 4=Critical)" << std::endl;
            return;
        }
        
        Task* newTask = new PriorityTask(title, description, dueDate, priority);
        tasks.insert(newTask);
        std::cout << "Priority task added successfully!" << std::endl;
    }
    
    bool removeTask(const std::string& title) {
        bool result = tasks.removeByTitle(title);
        if (result) {
            std::cout << "Task '" << title << "' removed successfully!" << std::endl;
        } else {
            std::cout << "Task '" << title << "' not found!" << std::endl;
        }
        return result;
    }
    
    void searchTask(const std::string& title) const {
        Task* task = tasks.searchByTitle(title);
        if (task != NULL) {
            std::cout << "Task found:" << std::endl;
            task->display();
        } else {
            std::cout << "Task '" << title << "' not found!" << std::endl;
        }
    }
    
    void sortByPriority() {
        if (tasks.getSize() <= 1) {
            std::cout << "Not enough tasks to sort!" << std::endl;
            return;
        }
        
        tasks.bubbleSort();
        std::cout << "Tasks sorted by priority (Highest first)!" << std::endl;
    }
    
    void displayAllTasks() const {
        if (tasks.isEmpty()) {
            std::cout << "No tasks available!" << std::endl;
            return;
        }
        
        std::cout << "\n=== ALL TASKS ===" << std::endl;
        std::cout << "Total tasks: " << tasks.getSize() << std::endl;
        tasks.display();
    }
    
    void markCompleted(const std::string& title) {
        Task* task = tasks.searchByTitle(title);
        if (task != NULL) {  
            task->setCompleted(true);
            std::cout << "Task '" << title << "' marked as completed!" << std::endl;
        } else {
            std::cout << "Task '" << title << "' not found!" << std::endl;
        }
    }
    
    int getTaskCount() const {
        return tasks.getSize();
    }
};

#endif
