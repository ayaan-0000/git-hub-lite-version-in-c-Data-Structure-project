#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "User.h"
#include "Repository.h"

using namespace std;

// Helper to split string by space
// Since we can't use vector in the core logic, we can use it here in main for parsing convenience
// OR we can write a custom splitter if we want to be strict about "No STL".
// The requirement says "don't use built in library of stl for link list , graphs, trees".
// It doesn't explicitly ban vector for simple string parsing in main, but to be safe and consistent,
// I will avoid vector here too and just use stringstream.

void printHelp() {
    cout << "\n=== GitLite Commands ===" << endl;
    cout << "[User Authentication]" << endl;
    cout << "  signup <username> <password>" << endl;
    cout << "  login <username> <password>" << endl;
    cout << "  logout" << endl;
    cout << "  change-password <old> <new>" << endl;
    
    cout << "\n[Repository Management]" << endl;
    cout << "  init <repo_name>              : Create a new repository" << endl;
    cout << "  add-file <filepath> <filename>: Add a file to staging" << endl;
    cout << "  commit <message>              : Save changes" << endl;
    
    cout << "\n[Branching & History]" << endl;
    cout << "  log                           : View commit history" << endl;
    cout << "  branch <branch_name>          : Create a new branch" << endl;
    cout << "  checkout <branch_name>        : Switch branches" << endl;
    cout << "  branches                      : List all branches" << endl;
    
    cout << "\n[System]" << endl;
    cout << "  exit                          : Close program" << endl;
    cout << "========================\n" << endl;
}

int main() {
    UserManager userManager;
    Repository repository;
    string input;

    cout << "Welcome to GitLite!" << endl;
    printHelp();

    while (true) {
        cout << "> ";
        getline(cin, input);
        
        if (input.empty()) continue;

        stringstream ss(input);
        string command;
        ss >> command;

        if (command == "exit") {
            break;
        } else if (command == "signup") {
            string user, pass;
            if (ss >> user >> pass) {
                userManager.signup(user, pass);
            } else {
                cout << "Usage: signup <username> <password>" << endl;
            }
        } else if (command == "login") {
            string user, pass;
            if (ss >> user >> pass) {
                userManager.login(user, pass);
            } else {
                cout << "Usage: login <username> <password>" << endl;
            }
        } else if (command == "logout") {
            userManager.logout();
        } else if (command == "change-password") {
            string oldPass, newPass;
            if (ss >> oldPass >> newPass) {
                userManager.changePassword(oldPass, newPass);
            } else {
                cout << "Usage: change-password <old> <new>" << endl;
            }
        } else if (command == "init") {
            // Check if logged in? Requirements don't explicitly say, but usually yes.
            // Let's allow it for now or check.
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            string repoName;
            if (ss >> repoName) {
                repository.init(repoName);
            } else {
                cout << "Usage: init <repo_name>" << endl;
            }
        } else if (command == "add-file") {
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            string path, name;
            if (ss >> path >> name) {
                repository.addFile(path, name);
            } else {
                cout << "Usage: add-file <filepath> <filename>" << endl;
            }
        } else if (command == "commit") {
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            // Message might contain spaces
            string message;
            string temp;
            getline(ss, temp); // Read rest of line
            // Trim leading space
            size_t first = temp.find_first_not_of(' ');
            if (string::npos != first) {
                message = temp.substr(first);
            }
            
            if (!message.empty()) {
                repository.commit(message);
            } else {
                cout << "Usage: commit <message>" << endl;
            }
        } else if (command == "log") {
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            repository.log();
        } else if (command == "branch") {
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            string branchName;
            if (ss >> branchName) {
                repository.createBranch(branchName);
            } else {
                cout << "Usage: branch <branch_name>" << endl;
            }
        } else if (command == "checkout") {
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            string branchName;
            if (ss >> branchName) {
                repository.checkout(branchName);
            } else {
                cout << "Usage: checkout <branch_name>" << endl;
            }
        } else if (command == "branches") {
            if (!userManager.getCurrentUser()) {
                cout << "Error: Please login first." << endl;
                continue;
            }
            repository.listBranches();
        } else {
            cout << "Unknown command. Type 'help' for list." << endl;
        }
    }

    return 0;
}
