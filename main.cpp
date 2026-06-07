#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

class BinaryTree {
private:
    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int value) : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root;

    static void clear(Node* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

    static Node* copy(Node* node) {
        if (!node) return nullptr;
        Node* newNode = new Node(node->data);
        newNode->left = copy(node->left);
        newNode->right = copy(node->right);
        return newNode;
    }

    static void inorderPrint(std::ostream& os, Node* node) {
        if (node) {
            inorderPrint(os, node->left);
            os << node->data << ' ';
            inorderPrint(os, node->right);
        }
    }

    static int countEven(Node* node) {
        if (!node) return 0;
        int cnt = (node->data % 2 == 0) ? 1 : 0;
        cnt += countEven(node->left);
        cnt += countEven(node->right);
        return cnt;
    }

    static bool allPositive(Node* node) {
        if (!node) return true;
        return (node->data > 0) && allPositive(node->left) && allPositive(node->right);
    }

    static Node* deleteLeaves(Node* node) {
        if (!node) return nullptr;
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        node->left = deleteLeaves(node->left);
        node->right = deleteLeaves(node->right);
        return node;
    }

    static double sumTree(Node* node, int& count) {
        if (!node) return 0.0;
        count++;
        double s = node->data;
        s += sumTree(node->left, count);
        s += sumTree(node->right, count);
        return s;
    }

    static bool findPath(Node* node, int x, std::vector<int>& path) {
        if (!node) return false;
        if (node->data == x) return true;

        path.push_back(0);
        if (findPath(node->left, x, path)) return true;
        path.pop_back();
        
        path.push_back(1);
        if (findPath(node->right, x, path)) return true;
        path.pop_back();
        return false;
    }

public:
    
    BinaryTree() : root(nullptr) {}

    BinaryTree(const BinaryTree& other) : root(copy(other.root)) {}

    BinaryTree& operator=(BinaryTree other) {
        std::swap(root, other.root);
        return *this;
    }

    ~BinaryTree() {
        clear(root);
    }

    bool insert(int x, const std::vector<int>& path) {

        if (path.empty()) {
            if (!root) {
                root = new Node(x);
                return true;
            }
            else {
                root->data = x;
                return true;
            }
        }

        if (!root) return false;

        Node* current = root;
      
        for (size_t i = 0; i < path.size() - 1; ++i) {
            int dir = path[i];
            if (dir == 0) {
                if (!current->left) return false; 
                current = current->left;
            }
            else if (dir == 1) {
                if (!current->right) return false; 
                current = current->right;
            }
            else {
                return false; 
            }
        }

        int lastDir = path.back();
        if (lastDir == 0) {
            if (current->left) {
                current->left->data = x;
                return true;
            }
            else {
                if (current->left == nullptr && current->right == nullptr) {
                    current->left = new Node(x);
                    return true;
                }
                return false;
            }
        }
        else if (lastDir == 1) {
            if (current->right) {
                current->right->data = x;
                return true;
            }
            else {
                if (current->left == nullptr && current->right == nullptr) {
                    current->right = new Node(x);
                    return true;
                }
                return false;
            }
        }
        return false;
    }

    friend std::ostream& operator<<(std::ostream& os, const BinaryTree& tree) {
        inorderPrint(os, tree.root);
        return os;
    }

    int countEven() const {
        return countEven(root);
    }

    bool allPositive() const {
        return allPositive(root);
    }

    void deleteLeaves() {
        root = deleteLeaves(root);
    }

    double average() const {
        int count = 0;
        double sum = sumTree(root, count);
        return (count == 0) ? 0.0 : sum / count;
    }

    std::vector<int> findPath(int x) const {
        std::vector<int> path;
        findPath(root, x, path);
        return path;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    BinaryTree tree;

    tree.insert(10, {});          
    tree.insert(5, { 0 });          
    tree.insert(15, { 1 });          
    tree.insert(3, { 0,0 });         
    tree.insert(7, { 0,1 });         
    tree.insert(12, { 1,0 });        
    tree.insert(18, { 1,1 });        

    std::cout << "Дерево: " << tree << std::endl;

    std::cout << "Четных чисел: " << tree.countEven() << std::endl;

    std::cout << "Все числа положительные: "
        << (tree.allPositive() ? "да" : "нет") << std::endl;

    std::cout << "Среднее арифметическое: " << tree.average() << std::endl;

    std::vector<int> path = tree.findPath(7);
    std::cout << "Путь к 7: ";
    for (int d : path) std::cout << d;
    std::cout << std::endl;

    tree.deleteLeaves();
    std::cout << "После удаления листьев: " << tree << std::endl;

    return 0;
}
