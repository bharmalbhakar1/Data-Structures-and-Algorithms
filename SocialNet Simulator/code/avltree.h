#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

struct Node {
    int key;
    string content;
    Node* left;
    Node* right;
    int height;

    Node(int k, string content) : key(k), left(nullptr), right(nullptr), height(0), content(content){}
};

class AVLTree {
private:
    Node* root;
    string toLower(string& s) {
        string res = s;
        transform(res.begin(), res.end(), res.begin(), ::tolower);
        return res;
    }
    bool isNumber(string& s) {
        return !s.empty() && all_of(s.begin(), s.end(), ::isdigit);
    }
    int compareContent(string& a, string& b) {
        bool na = isNumber(a), nb = isNumber(b);
        if (na && nb) {
            int numA = stoi(a);
            int numB = stoi(b);
            if (numA < numB) return -1;
            if (numA > numB) return 1;
            return 0;
        }
        string la = toLower(a), lb = toLower(b);
        if (la < lb) return -1;
        if (la > lb) return 1;
        return 0;
    }
    int height(Node* N) {
        if (N == nullptr)
            return -1;
        return N->height;
    }
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }
    Node* leftRotate(Node* y) {
        Node* x = y->right;
        Node* T2 = x->left;
        x->left = y;
        y->right = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }
    int getBalance(Node* N) {
        if (N == nullptr)
            return 0;
        return height(N->left) - height(N->right);
    }
    Node* insertHelper(Node* node, int key, string content) {
        if (node == nullptr)
            return new Node(key, content);
        if (key < node->key)
            node->left = insertHelper(node->left, key, content);
        else if (key > node->key)
            node->right = insertHelper(node->right, key, content);
        else {
            int cmp = compareContent(content, node->content);
            if (cmp > 0)
                node->left = insertHelper(node->left, key, content);
            else if (cmp < 0)
                node->right = insertHelper(node->right, key, content);
            else
                return node; 
        }
        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);
        if (balance > 1 && node->left->key > key){
            return rightRotate(node);
        }
        if (balance < -1 && key > node->right->key){
            return leftRotate(node);
        }
        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current && current->left != nullptr)
            current = current->left;
        return current;
    }
    Node* deleteNodeHelper(Node* root, int key) {
        if (root == nullptr) return root;
        if (key < root->key)
            root->left = deleteNodeHelper(root->left, key);
        else if (key > root->key)
            root->right = deleteNodeHelper(root->right, key);
        else {
            if ((root->left == nullptr) || (root->right == nullptr)) {
                Node* temp = root->left ? root->left : root->right;
                if (temp == nullptr) {
                    temp = root;
                    root = nullptr;
                } else
                    *root = *temp;
                delete temp;
            } else {
                Node* temp = minValueNode(root->right);
                root->key = temp->key;
                root->right = deleteNodeHelper(root->right, temp->key);
            }
        }
        if (root == nullptr) return root;
        root->height = 1 + max(height(root->left), height(root->right));
        int balance = getBalance(root);
        if (balance > 1 && getBalance(root->left) >= 0)
            return rightRotate(root);
        if (balance > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
        if (balance < -1 && getBalance(root->right) <= 0)
            return leftRotate(root);
        if (balance < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
        return root;
    }
    void deleteTree(Node* node) {
        if (node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    
    AVLTree() {
        root = nullptr;
    }
    ~AVLTree() {
        deleteTree(root);
    }
    Node* r() { 
        return root; 
    }
    void insert(int key, string content) {
        root = insertHelper(root, key, content);
    }
    void deleteNode(int key) {
        root = deleteNodeHelper(root, key);
    }
    int getRootBalanceFactor() {
        if(root== NULL) return 10;
        return getBalance(root);
    }
    void printRecentPosts(Node* root, int &N) {
        if (root == nullptr || N <= 0) return;  
        printRecentPosts(root->right, N);
        if (N <= 0) return;  
        cout << root->content << endl;
        N--;                 
        printRecentPosts(root->left, N);
    }
    void postorderTraversal(Node* root, int N) {
        if (N == 0) return;
        printRecentPosts(root, N);
    }
};

#endif
