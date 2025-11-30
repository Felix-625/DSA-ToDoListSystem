#include <iostream>
#include <string>
#include <limits>
#include "TaskManager.h"

using namespace std;

void displayMenu() {
    cout << "\n=== TASK SCHEDULER APPLICATION ===" << endl;
    cout << "1. Add Simple Task" << endl;
    cout << "2. Add Priority Task" << endl;
    cout << "3. Remove Task" << endl;
    cout << "4. Search Task" << endl;
    cout << "5. Sort Tasks by Priority" << endl;
    cout << "6. Display All Tasks" << endl;
    cout << "7. Mark Task as Completed" << endl;
    cout << "8. Exit" << endl;
    cout << "Choose an option (1-8): ";
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string getInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return input;
}

int main() {
    TaskManager taskManager;
    int choice;
    
    cout << "Welcome to Task Scheduler!" << endl;
    cout << "Manage your tasks efficiently with this application." << endl;
    
    do {
        displayMenu();
        cin >> choice;
        clearInputBuffer();
        
        switch(choice) {
            case 1: {
                cout << "\n--- Add Simple Task ---" << endl;
                string title = getInput("Enter task title: ");
                string description = getInput("Enter task description: ");
                string dueDate = getInput("Enter due date (YYYY-MM-DD): ");
                
                if (title.empty()) {
                    cout << "Error: Task title cannot be empty!" << endl;
                } else {
                    taskManager.addSimpleTask(title, description, dueDate);
                }
                break;
            }
            
            case 2: {
                cout << "\n--- Add Priority Task ---" << endl;
                string title = getInput("Enter task title: ");
                string description = getInput("Enter task description: ");
                string dueDate = getInput("Enter due date (YYYY-MM-DD): ");
                
                int priority;
                cout << "Enter priority (1=Low, 2=Medium, 3=High, 4=Critical): ";
                cin >> priority;
                clearInputBuffer();
                
                if (title.empty()) {
                    cout << "Error: Task title cannot be empty!" << endl;
                } else {
                    taskManager.addPriorityTask(title, description, dueDate, priority);
                }
                break;
            }
            
            case 3: {
                cout << "\n--- Remove Task ---" << endl;
                string title = getInput("Enter task title to remove: ");
                if (!title.empty()) {
                    taskManager.removeTask(title);
                } else {
                    cout << "Error: Task title cannot be empty!" << endl;
                }
                break;
            }
            
            case 4: {
                cout << "\n--- Search Task ---" << endl;
                string title = getInput("Enter task title to search: ");
                if (!title.empty()) {
                    taskManager.searchTask(title);
                } else {
                    cout << "Error: Task title cannot be empty!" << endl;
                }
                break;
            }
            
            case 5: {
                cout << "\n--- Sort Tasks by Priority ---" << endl;
                taskManager.sortByPriority();
                break;
            }
            
            case 6: {
                taskManager.displayAllTasks();
                break;
            }
            
            case 7: {
                cout << "\n--- Mark Task as Completed ---" << endl;
                string title = getInput("Enter task title to mark as completed: ");
                if (!title.empty()) {
                    taskManager.markCompleted(title);
                } else {
                    cout << "Error: Task title cannot be empty!" << endl;
                }
                break;
            }
            
            case 8: {
                cout << "Thank you for using Task Scheduler!" << endl;
                cout << "Goodbye!" << endl;
                break;
            }
            
            default: {
                cout << "Invalid choice! Please enter a number between 1-8." << endl;
                break;
            }
        }
        
        if (choice != 8) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
        
    } while (choice != 8);
    
    return 0;
}
