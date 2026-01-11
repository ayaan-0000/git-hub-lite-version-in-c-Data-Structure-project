#ifndef USER_H
#define USER_H

#include "DataStructures.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct User {
    string username;
    string passwordHash; // Stored as hash
    string email;

    User() {}
    User(string u, string p, string e = "") : username(u), passwordHash(p), email(e) {}
};

class UserManager {
private:
    HashTable<string, User*> users; // Username -> User*
    LinkedList<User*> userList;     // Maintains registration order
    Stack<User*> sessionStack;      // Maintains login history (current user is top)
    const string USER_FILE = "users.txt";

    void loadUsers() {
        ifstream file(USER_FILE);
        if (!file.is_open()) return;

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string username, passwordHash, email;
            if (getline(ss, username, ',') && 
                getline(ss, passwordHash, ',')) {
                
                // Try to get email, if not present (old format), it will be empty
                getline(ss, email);
                
                User* newUser = new User(username, passwordHash, email);
                users.insert(username, newUser);
                userList.push_back(newUser);
            }
        }
        file.close();
    }

    void saveUserToFile(const User* user) {
        ofstream file(USER_FILE, ios::app);
        if (file.is_open()) {
            file << user->username << "," << user->passwordHash << "," << user->email << endl;
            file.close();
        }
    }

    void saveAllUsers() {
        ofstream file(USER_FILE); // Overwrite mode
        if (!file.is_open()) return;

        Node<User*>* current = userList.head;
        while (current) {
            file << current->data->username << "," 
                 << current->data->passwordHash << "," 
                 << current->data->email << endl;
            current = current->next;
        }
        file.close();
    }

public:
    UserManager() {
        loadUsers();
    }

    ~UserManager() {
        // Cleanup users if needed, but they are pointers.
        // In a real app we'd delete the User objects.
        // For this lab, we can iterate userList and delete.
        Node<User*>* current = userList.head;
        while (current) {
            delete current->data;
            current = current->next;
        }
    }

    bool signup(string username, string password, string email = "") {
        if (users.contains(username)) {
            cout << "Error: Username '" << username << "' already exists." << endl;
            return false;
        }

        // Hash password using Instructor Hash (String version)
        int passHashInt = InstructorHash::hashString(password);
        string passHash = to_string(passHashInt);

        User* newUser = new User(username, passHash, email);
        users.insert(username, newUser);
        userList.push_back(newUser);
        
        saveUserToFile(newUser);
        
        cout << "User '" << username << "' registered successfully." << endl;
        return true;
    }

    bool login(string username, string password) {
        User* user = nullptr;
        if (!users.get(username, user)) {
            cout << "Error: User not found." << endl;
            return false;
        }

        int passHashInt = InstructorHash::hashString(password);
        string passHash = to_string(passHashInt);

        if (user->passwordHash == passHash) {
            sessionStack.push(user);
            cout << "User '" << username << "' logged in successfully." << endl;
            return true;
        } else {
            cout << "Error: Incorrect password." << endl;
            return false;
        }
    }

    void logout() {
        if (sessionStack.isEmpty()) {
            cout << "Error: No user currently logged in." << endl;
            return;
        }
        User* user = sessionStack.top();
        sessionStack.pop();
        cout << "User '" << user->username << "' logged out." << endl;
    }

    User* getCurrentUser() {
        if (sessionStack.isEmpty()) return nullptr;
        return sessionStack.top();
    }

    bool changePassword(string oldPassword, string newPassword) {
        User* currentUser = getCurrentUser();
        if (!currentUser) {
            cout << "Error: You must be logged in to change password." << endl;
            return false;
        }

        int oldHashInt = InstructorHash::hashString(oldPassword);
        string oldHash = to_string(oldHashInt);

        if (currentUser->passwordHash == oldHash) {
            int newHashInt = InstructorHash::hashString(newPassword);
            currentUser->passwordHash = to_string(newHashInt);
            
            saveAllUsers(); // Rewrite file with new password
            
            cout << "Password changed successfully." << endl;
            return true;
        } else {
            cout << "Error: Old password incorrect." << endl;
            return false;
        }
    }
};

#endif
