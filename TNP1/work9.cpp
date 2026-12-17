#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }

    if (value < root->value) {
        insertNode(root->left, value);
    } else {
        insertNode(root->right, value);
    }
}

Node* buildTree(const std::vector<int>& values) {
    Node* root = nullptr;

    try {
        for (int value : values) {
            insertNode(root, value);
        }
    } catch (...) {
        destroyTree(root);
        throw;
    }

    return root;
}

bool contains(const Node* root, int value) {
    if (root == nullptr) {
        return false;
    }

    if (value == root->value) {
        return true;
    }

    if (value < root->value) {
        return contains(root->left, value);
    }

    return contains(root->right, value);
}

void collectInorder(const Node* root, std::vector<int>& values) {
    if (root == nullptr) {
        return;
    }

    collectInorder(root->left, values);
    values.push_back(root->value);
    collectInorder(root->right, values);
}

void printPreorder(const Node* root) {
    if (root == nullptr) {
        return;
    }
    std::cout << root->value << ' ';
    printPreorder(root->left);
    printPreorder(root->right);
}

void printInorder(const Node* root) {
    if (root == nullptr) {
        return;
    }
    printInorder(root->left);
    std::cout << root->value << ' ';
    printInorder(root->right);
}

int main() {
    std::vector<int> values = {8, 3, 10, 1, 6, 14, 4, 7, 13};
    Node* root = buildTree(values);

    std::cout << "Preorder: ";
    printPreorder(root);
    std::cout << '\n';

    std::cout << "Inorder: ";
    printInorder(root);
    std::cout << '\n';

    insertNode(root, 8);
    std::cout << "Inorder после повтора 8: ";
    printInorder(root);
    std::cout << '\n';

    std::cout << "contains 7:  " << std::boolalpha << contains(root, 7) << '\n';
    std::cout << "contains 99: " << contains(root, 99) << '\n';

    std::vector<int> ordered;
    collectInorder(root, ordered);
    bool nondecreasing = std::is_sorted(ordered.begin(), ordered.end());
    std::cout << "sorted: " << nondecreasing << '\n';

    destroyTree(root);
    root = nullptr;

    return 0;
}