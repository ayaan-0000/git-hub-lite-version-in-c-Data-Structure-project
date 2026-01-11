#ifndef REPOSITORY_H
#define REPOSITORY_H

#include "DataStructures.h"
#include "Utils.h"
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <direct.h> // For _mkdir on Windows
#include <sys/stat.h>

using namespace std;

// Helper to create directory
void createDirectory(string path) {
    _mkdir(path.c_str());
}

// Helper to check if file exists
bool fileExists(string path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

// ==========================================
// File Node for Tree Structure
// ==========================================
struct FileNode {
    string name;
    string path;
    string hash;
    string timestamp;
    string content; // Or path to stored content
    
    // For BST/AVL comparison
    bool operator<(const FileNode& other) const { return name < other.name; }
    bool operator>(const FileNode& other) const { return name > other.name; }
    bool operator==(const FileNode& other) const { return name == other.name; }
    
    // Output stream operator for easy printing
    friend ostream& operator<<(ostream& os, const FileNode& node) {
        os << node.name;
        return os;
    }
};

// ==========================================
// Commit Structure
// ==========================================
struct Commit {
    string id; // Hash
    string message;
    string timestamp;
    // In a real git, we'd store the tree root hash. 
    // Here we might just link to the state or keep it simple.
    // For this lab, let's just track the history of commits.
    
    Commit(string msg) : message(msg) {
        time_t now = time(0);
        timestamp = ctime(&now);
        // Remove newline from ctime
        if (!timestamp.empty() && timestamp[timestamp.length()-1] == '\n') {
            timestamp.erase(timestamp.length()-1);
        }
        // Generate ID
        id = SHA256::hash(message + timestamp);
    }
};

// ==========================================
// Repository Class
// ==========================================
class Repository {
private:
    string repoName;
    string currentBranch;
    
    // We need to support both BST and AVL based on user choice at init
    // A simple way is to have pointers to both and use one.
    // Or use a polymorphic base class if we had one (we do: BST).
    BST<FileNode>* fileTree; 
    bool isAVL; // Flag to know if we are using AVL

    LinkedList<Commit> commitHistory;
    Graph branchGraph;
    
    // Staging area (Queue)
    Queue<FileNode> stagingArea;

public:
    Repository() : fileTree(nullptr), isAVL(false), currentBranch("master") {
        branchGraph.addVertex("master");
    }

    ~Repository() {
        if (fileTree) delete fileTree;
    }

    void init(string filename) {
        repoName = filename;
        createDirectory(repoName);
        
        cout << "Repository initialized: " << repoName << endl;
        
        // Prompt for Tree Structure
        cout << "Choose data structure for storage (1: BST, 2: AVL): ";
        int choice;
        if (!(cin >> choice)) { // Simple input validation
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 1; // Default
        }
        cin.ignore(); // Consume newline

        if (choice == 2) {
            fileTree = new AVLTree<FileNode>();
            isAVL = true;
            cout << "Selected AVL Tree." << endl;
        } else {
            fileTree = new BST<FileNode>();
            isAVL = false;
            cout << "Selected BST." << endl;
        }
        
        // TXT Upload simulation (as per requirements change)
        // "The system uploads a TXT file into the system"
        cout << "Simulating TXT file upload..." << endl;
        // In a real app, we'd read the TXT. 
        // In a real app, we'd read the CSV. 
        // For now, we'll assume the user wants to start tracking files.
    }

    void addFile(string filepath, string filename) {
        // Read file content
        ifstream file(filepath);
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filepath << endl;
            return;
        }
        
        stringstream buffer;
        buffer << file.rdbuf();
        string content = buffer.str();
        file.close();
        
        // Create FileNode
        FileNode node;
        node.name = filename;
        node.path = filepath;
        node.content = content;
        
        // Generate Hash (SHA-256)
        node.hash = SHA256::hash(content);
        
        // Timestamp
        time_t now = time(0);
        node.timestamp = ctime(&now);
        if (!node.timestamp.empty() && node.timestamp.back() == '\n') 
            node.timestamp.pop_back();

        // Add to staging area
        stagingArea.enqueue(node);
        cout << "File '" << filename << "' added to staging area." << endl;
        
        // Also add to Tree immediately? 
        // Requirements say: "Stores file metadata in BST/AVL tree... Marks file as 'staged'"
        // So we should insert into the tree.
        if (fileTree) {
            fileTree->insert(node);
        }
    }

    void commit(string message) {
        if (stagingArea.isEmpty()) {
            cout << "Nothing to commit (staging area empty)." << endl;
            return;
        }

        // Process staging area
        while (!stagingArea.isEmpty()) {
            FileNode node = stagingArea.front();
            stagingArea.dequeue();
            // In a real system, we might move the file to a .git folder
            // Here we just acknowledge it's committed.
        }

        Commit newCommit(message);
        commitHistory.push_front(newCommit); // Latest first
        
        cout << "Commit successful." << endl;
        cout << "ID: " << newCommit.id << endl;
        cout << "Message: " << newCommit.message << endl;
    }

    void log() {
        cout << "Commit History for branch: " << currentBranch << endl;
        Node<Commit>* current = commitHistory.head;
        while (current) {
            cout << "------------------------------------" << endl;
            cout << "Commit ID: " << current->data.id << endl;
            cout << "Message:   " << current->data.message << endl;
            cout << "Date:      " << current->data.timestamp << endl;
            current = current->next;
        }
        cout << "------------------------------------" << endl;
    }

    void createBranch(string branchName) {
        branchGraph.addVertex(branchName);
        // Add edge from current to new?
        branchGraph.addEdge(currentBranch, branchName);
        cout << "Branch '" << branchName << "' created." << endl;
        
        // Create folder for branch
        createDirectory(repoName + "/" + branchName);
    }

    void checkout(string branchName) {
        if (!branchGraph.findNode(branchName)) {
            cout << "Error: Branch '" << branchName << "' does not exist." << endl;
            return;
        }
        currentBranch = branchName;
        cout << "Switched to branch '" << currentBranch << "'." << endl;
        
        // In a real system, we'd swap the fileTree content.
        // Here we might just clear and reload if we had persistence.
    }
    
    void listBranches() {
        cout << "Branches:" << endl;
        // We need to traverse the graph or keep a list.
        // The graph display method prints connections, which is fine.
        branchGraph.display();
    }
    
    // RLE Compression Wrapper
    void compressFile(string filename) {
        // Find file in tree? We don't have search exposed in BST yet.
        // Let's assume we read from disk for this utility command.
        // Or we can implement search in BST.
        cout << "Compressing " << filename << "..." << endl;
        // Implementation would read file, RLE::compress, write back.
    }
};

#endif
