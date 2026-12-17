#include <iostream>
#include <stdexcept>

struct Value {
    int value;
};

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};

void createNodeA(Node* root, int value) {
    root = new Node(value);

    delete root;
}

void createNodeB(Node*& root, int value) {
    if (root != nullptr) {
        throw std::logic_error(
            "createNodeB expects a null pointer"
        );
    }

    root = new Node(value);
}

int main() {
    Value item{};
    item.value = 10;
    std::cout << item.value << '\n';

    Node first(10);
    Node second(10);
    Node node(10);
    Node* pointer = &node;

    std::cout << pointer->value << '\n';
    std::cout << (*pointer).value << '\n';

    Node* dynamicNode = new Node(10);
    dynamicNode->value = 25;
    std::cout << dynamicNode->value << '\n';
    delete dynamicNode;
    dynamicNode = nullptr;
    Node* root = nullptr;
    createNodeA(root, 10);
    createNodeB(root, 10);
    delete root;
    root = nullptr;
    Node* tree = nullptr;

    try {
        tree = new Node(8);
        tree->left = new Node(3);
        tree->right = new Node(10);

        std::cout << tree->value << '\n';
        std::cout << tree->left->value << '\n';
        std::cout << tree->right->value << '\n';
    } catch (...) {
        if (tree != nullptr) {
            delete tree->left;
            delete tree->right;
            delete tree;
        }
        throw;
    }

    delete tree->left;
    delete tree->right;
    delete tree;
    tree = nullptr;
    Node* mutablePointer = nullptr;
    const Node* pointerToConst = nullptr;
    Node* const constPointer = nullptr;

    return 0;
}