
#include <algorithm>
#include <iostream>

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
    explicit Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(const Node* n) { return n ? n->height : 0; }


int balanceFactor(const Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void updateHeight(Node* n) {
    n->height = 1 + std::max(height(n->left), height(n->right));
}


Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);   
    updateHeight(x);
    return x;          
}


Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* node, int key) {
  
    if (!node) return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else {
        std::cout << "  " << key << " already exists, ignored\n";
        return node;
    }


    updateHeight(node);
    int bf = balanceFactor(node);

  
    if (bf > 1) {                                  
        if (key < node->left->key) {
            std::cout << "  Imbalance at " << node->key << ": LL -> right rotation\n";
            return rotateRight(node);
        }
        std::cout << "  Imbalance at " << node->key << ": LR -> left-right rotation\n";
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1) {                                 // right heavy
        if (key > node->right->key) {
            std::cout << "  Imbalance at " << node->key << ": RR -> left rotation\n";
            return rotateLeft(node);
        }
        std::cout << "  Imbalance at " << node->key << ": RL -> right-left rotation\n";
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;                                  
}


void printTree(const Node* node, int depth = 0) {
    if (!node) return;
    printTree(node->right, depth + 1);
    for (int i = 0; i < depth; ++i) std::cout << "      ";
    std::cout << node->key << "(" << balanceFactor(node) << ")\n";
    printTree(node->left, depth + 1);
}

void destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int main() {
    Node* root = nullptr;


    for (int key : {30, 20, 10, 40, 50, 5, 8, 60, 55}) {
        std::cout << "Insert " << key << "\n";
        root = insert(root, key);
    }

    std::cout << "\nTree, shown as key(balance factor):\n";
    printTree(root);

    std::cout << "\nEnter more integers to insert (any letter to quit):\n";
    int key;
    while (std::cin >> key) {
        root = insert(root, key);
        printTree(root);
    }

    destroy(root);
    return 0;
}
