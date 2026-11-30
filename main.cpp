#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
        height = 1;   // a new node is a leaf
    }
};

int height(Node* n) {
    return n ? n->height : 0;   // empty tree has height 0
}

int getBalance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);   // y is now lower, so update it first
    updateHeight(x);
    return x;          // x is the new root of this subtree
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);
    return y;
}
Node* insert(Node* node, int key) {
    // 1. normal BST insert
    if (node == nullptr)
        return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;   // ignore duplicates

    // 2. update height and check balance
    updateHeight(node);
    int balance = getBalance(node);

    // 3. fix imbalance
    if (balance > 1 && key < node->left->key)        // Left-Left
        return rightRotate(node);

    if (balance < -1 && key > node->right->key)      // Right-Right
        return leftRotate(node);

    if (balance > 1 && key > node->left->key) {      // Left-Right
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < node->right->key) {    // Right-Left
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}
void preorder(Node* node) {
    if (node == nullptr) return;
    cout << node->key << " ";
    preorder(node->left);
    preorder(node->right);
}

int main() {
    Node* root = nullptr;
    int keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};

    for (int k : keys)
        root = insert(root, k);

    cout << "Tree after 10 inserts (preorder): ";
    preorder(root);
    cout << endl;

    root = insert(root, 44);

    cout << "Tree after inserting 44 (preorder): ";
    preorder(root);
    cout << endl;

    return 0;
}
