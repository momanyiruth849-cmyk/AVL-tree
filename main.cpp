#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;

    explicit Node(int value)
        : data(value), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* node) {
    return node == nullptr ? 0 : node->height;
}

int balanceFactor(Node* node) {
    return node == nullptr ? 0 : height(node->left) - height(node->right);
}

void updateHeight(Node* node) {
    node->height = 1 + max(height(node->left), height(node->right));
}

// LL imbalance: rotate right.
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* transferred = x->right;

    x->right = y;
    y->left = transferred;

    updateHeight(y);
    updateHeight(x);
    return x;
}

// RR imbalance: rotate left.
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* transferred = y->left;

    y->left = x;
    x->right = transferred;

    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* root, int value) {
    // Step 1: Insert using Binary Search Tree rules.
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else {
        return root; // Do not insert duplicate values.
    }

    // Step 2: Update height and calculate balance factor.
    updateHeight(root);
    int balance = balanceFactor(root);

    // Step 3: Detect and correct the four imbalance cases.

    // LL case.
    if (balance > 1 && value < root->left->data) {
        return rotateRight(root);
    }

    // RR case.
    if (balance < -1 && value > root->right->data) {
        return rotateLeft(root);
    }

    // LR case.
    if (balance > 1 && value > root->left->data) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // RL case.
    if (balance < -1 && value < root->right->data) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Print the tree sideways: right subtree appears above the node.
void displayTree(Node* root, int space = 0) {
    if (root == nullptr) return;

    const int indentation = 6;
    space += indentation;

    displayTree(root->right, space);

    cout << '\n';
    for (int i = indentation; i < space; ++i) {
        cout << ' ';
    }
    cout << root->data;

    displayTree(root->left, space);
}

void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;

    // Elements given in the assignment.
    int elements[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    int count = sizeof(elements) / sizeof(elements[0]);

    cout << "AVL Tree - Assignment Insertion\n";
    cout << "Inserting the original elements:\n";

    for (int i = 0; i < count; ++i) {
        cout << elements[i] << " ";
        root = insert(root, elements[i]);
    }

    cout << "\n\nAVL tree before inserting 44:\n";
    displayTree(root);
    cout << "\n\n";

    // Insert the additional element specified in the assignment.
    const int newElement = 44;
    cout << "Inserting new element: " << newElement << "\n";
    root = insert(root, newElement);

    cout << "\nAVL tree after inserting 44:\n";
    displayTree(root);

    cout << "\n\nInorder traversal: ";
    inorder(root);
    cout << '\n';

    destroyTree(root);
    return 0;
}
