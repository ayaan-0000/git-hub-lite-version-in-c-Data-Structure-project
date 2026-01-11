#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// ==========================================
// Generic Node
// ==========================================
template <typename T>
struct Node {
    T data;
    Node* next;

    Node(T val) : data(val), next(nullptr) {}
};

// ==========================================
// Linked List
// ==========================================
template <typename T>
class LinkedList {
public:
    Node<T>* head;
    Node<T>* tail;
    int size;

    LinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~LinkedList() {
        clear();
    }

    void push_back(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    void push_front(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
        size++;
    }

    void clear() {
        Node<T>* current = head;
        while (current) {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
        head = tail = nullptr;
        size = 0;
    }

    bool isEmpty() const {
        return size == 0;
    }
};

// ==========================================
// Stack
// ==========================================
template <typename T>
class Stack {
private:
    Node<T>* topNode;
    int size;

public:
    Stack() : topNode(nullptr), size(0) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(T val) {
        Node<T>* newNode = new Node<T>(val);
        newNode->next = topNode;
        topNode = newNode;
        size++;
    }

    void pop() {
        if (isEmpty()) return;
        Node<T>* temp = topNode;
        topNode = topNode->next;
        delete temp;
        size--;
    }

    T top() const {
        if (isEmpty()) throw runtime_error("Stack is empty");
        return topNode->data;
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }
};

// ==========================================
// Queue
// ==========================================
template <typename T>
class Queue {
private:
    Node<T>* frontNode;
    Node<T>* rearNode;
    int size;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), size(0) {}

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    void enqueue(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        size++;
    }

    void dequeue() {
        if (isEmpty()) return;
        Node<T>* temp = frontNode;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        size--;
    }

    T front() const {
        if (isEmpty()) throw runtime_error("Queue is empty");
        return frontNode->data;
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }
};

// ==========================================
// Hash Table
// ==========================================
template <typename K, typename V>
struct HashNode {
    K key;
    V value;
    HashNode* next;

    HashNode(K k, V v) : key(k), value(v), next(nullptr) {}
};

template <typename K, typename V>
class HashTable {
private:
    HashNode<K, V>** table;
    int capacity;
    int size;

    int hashFunction(K key) {
        // Simple hash for strings, can be specialized
        // Assuming K is string for this project mostly
        unsigned long hash = 5381;
        // This is a placeholder, actual hash logic might need to be adapted based on K
        // For now, let's assume K has a method or we use a generic approach
        // Since we can't easily specialize in a single file without more code, 
        // let's rely on a helper or assume string.
        // For simplicity in this template, let's assume we pass a hash function or K is string-convertible
        return 0; // TO BE IMPLEMENTED properly in usage or specialization
    }

    // Helper for string hashing if K is string
    int hashString(const string& s) {
        unsigned long hash = 5381;
        for (char c : s) {
            hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
        }
        return hash % capacity;
    }

public:
    HashTable(int cap = 100) : capacity(cap), size(0) {
        table = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) table[i] = nullptr;
    }

    ~HashTable() {
        for (int i = 0; i < capacity; i++) {
            HashNode<K, V>* entry = table[i];
            while (entry) {
                HashNode<K, V>* prev = entry;
                entry = entry->next;
                delete prev;
            }
        }
        delete[] table;
    }

    // Specialized insert for string keys
    void insert(string key, V value) {
        int index = hashString(key);
        HashNode<K, V>* prev = nullptr;
        HashNode<K, V>* entry = table[index];

        while (entry != nullptr && entry->key != key) {
            prev = entry;
            entry = entry->next;
        }

        if (entry == nullptr) {
            entry = new HashNode<K, V>(key, value);
            if (prev == nullptr) {
                table[index] = entry;
            } else {
                prev->next = entry;
            }
            size++;
        } else {
            entry->value = value;
        }
    }

    bool get(string key, V& value) {
        int index = hashString(key);
        HashNode<K, V>* entry = table[index];
        while (entry != nullptr) {
            if (entry->key == key) {
                value = entry->value;
                return true;
            }
            entry = entry->next;
        }
        return false;
    }
    
    bool contains(string key) {
        V temp;
        return get(key, temp);
    }
};

// ==========================================
// Binary Search Tree (BST)
// ==========================================
template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;
    int height; // For AVL

    TreeNode(T val) : data(val), left(nullptr), right(nullptr), height(1) {}
};

template <typename T>
class BST {
protected:
    TreeNode<T>* root;

    void insert(TreeNode<T>*& node, T val) {
        if (!node) {
            node = new TreeNode<T>(val);
            return;
        }
        if (val < node->data) {
            insert(node->left, val);
        } else if (val > node->data) {
            insert(node->right, val);
        }
        // Duplicate handling can be added here
    }

    void inOrder(TreeNode<T>* node) {
        if (!node) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }
    
    void clear(TreeNode<T>* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    virtual ~BST() { clear(root); }

    virtual void insert(T val) {
        insert(root, val);
    }

    void display() {
        inOrder(root);
        cout << endl;
    }
    
    TreeNode<T>* getRoot() { return root; }
};

// ==========================================
// AVL Tree
// ==========================================
template <typename T>
class AVLTree : public BST<T> {
    int height(TreeNode<T>* N) {
        if (N == nullptr) return 0;
        return N->height;
    }

    int max(int a, int b) {
        return (a > b) ? a : b;
    }

    TreeNode<T>* rightRotate(TreeNode<T>* y) {
        TreeNode<T>* x = y->left;
        TreeNode<T>* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    TreeNode<T>* leftRotate(TreeNode<T>* x) {
        TreeNode<T>* y = x->right;
        TreeNode<T>* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    int getBalance(TreeNode<T>* N) {
        if (N == nullptr) return 0;
        return height(N->left) - height(N->right);
    }

    TreeNode<T>* insertAVL(TreeNode<T>* node, T key) {
        if (node == nullptr)
            return (new TreeNode<T>(key));

        if (key < node->data)
            node->left = insertAVL(node->left, key);
        else if (key > node->data)
            node->right = insertAVL(node->right, key);
        else
            return node;

        node->height = 1 + max(height(node->left), height(node->right));

        int balance = getBalance(node);

        // Left Left Case
        if (balance > 1 && key < node->left->data)
            return rightRotate(node);

        // Right Right Case
        if (balance < -1 && key > node->right->data)
            return leftRotate(node);

        // Left Right Case
        if (balance > 1 && key > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Left Case
        if (balance < -1 && key < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

public:
    void insert(T val) override {
        this->root = insertAVL(this->root, val);
    }
};

// ==========================================
// Graph
// ==========================================
// Simple Adjacency List Graph for Branching
struct GraphNode {
    string name;
    LinkedList<string> neighbors; // List of neighbor names
    
    GraphNode(string n) : name(n) {}
    
    // Operator overloading for LinkedList compatibility if needed
    bool operator==(const GraphNode& other) const { return name == other.name; }
};

class Graph {
private:
    // A list of graph nodes, where each node has a list of neighbors
    // Since we can't use map, we'll use a linked list of GraphNodes
    // Or a Hash Table mapping name -> GraphNode
    
    struct GNode {
        string name;
        LinkedList<string>* adj;
        GNode* next;
        
        GNode(string n) : name(n), next(nullptr) {
            adj = new LinkedList<string>();
        }
        ~GNode() { delete adj; }
    };
    
    GNode* head;

public:
    Graph() : head(nullptr) {}
    
    ~Graph() {
        GNode* current = head;
        while(current) {
            GNode* next = current->next;
            delete current;
            current = next;
        }
    }

    void addVertex(string name) {
        if (findNode(name)) return;
        GNode* newNode = new GNode(name);
        newNode->next = head;
        head = newNode;
    }

    void addEdge(string src, string dest) {
        addVertex(src);
        addVertex(dest);
        
        GNode* srcNode = findNode(src);
        if (srcNode) {
            srcNode->adj->push_back(dest);
        }
    }
    
    GNode* findNode(string name) {
        GNode* current = head;
        while(current) {
            if (current->name == name) return current;
            current = current->next;
        }
        return nullptr;
    }

    void display() {
        GNode* current = head;
        while(current) {
            cout << current->name << " -> ";
            Node<string>* neighbor = current->adj->head;
            while(neighbor) {
                cout << neighbor->data << " ";
                neighbor = neighbor->next;
            }
            cout << endl;
            current = current->next;
        }
    }
    
    // DFS/BFS can be implemented here
};

#endif
