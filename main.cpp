#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// Custom Vector
template <typename T>
class CustomVector {
    T* data;
    int capacity, length;

public:
    CustomVector() : capacity(2), length(0) {
        data = new T[capacity];
    }

    CustomVector(const CustomVector&) = delete;
    CustomVector& operator=(const CustomVector&) = delete;

    ~CustomVector() {
        delete[] data;
    }

    void push_back(T value) {
        if (length == capacity) {
            int newCapacity = capacity * 2;
            T* temp = new T[newCapacity];

            for (int i = 0; i < length; i++)
                temp[i] = data[i];

            delete[] data;
            data = temp;
            capacity = newCapacity;
        }
        data[length++] = value;
    }

    T& ref(int index) {
        if (index < 0 || index >= length)
            throw out_of_range("Invalid index");
        return data[index];
    }

    T at(int index) {
        return ref(index);
    }

    int size() const {
        return length;
    }
};

// Custom Binary Search Tree
template <typename T>
class CustomTree {
    struct Node {
        T value;
        Node* left;
        Node* right;

        Node(T v) : value(v), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    Node* insert(Node* node, T value) {
        if (!node) return new Node(value);

        if (value < node->value)
            node->left = insert(node->left, value);
        else if (value > node->value)
            node->right = insert(node->right, value);

        return node;
    }

    bool search(Node* node, T value) {
        if (!node) return false;
        if (node->value == value) return true;

        return value < node->value
            ? search(node->left, value)
            : search(node->right, value);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->value << " ";
        inorder(node->right);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    CustomTree() = default;
    CustomTree(const CustomTree&) = delete;
    CustomTree& operator=(const CustomTree&) = delete;

    ~CustomTree() {
        clear(root);
    }

    void add(T value) {
        root = insert(root, value);
    }

    bool contains(T value) {
        return search(root, value);
    }

    void display() {
        inorder(root);
    }
};

// Custom Map
template <typename K, typename V>
class CustomMap {
    struct Entry {
        K key;
        V value;
    };

    CustomVector<Entry> entries;

public:
    void put(K key, V value) {
        for (int i = 0; i < entries.size(); i++) {
            if (entries.ref(i).key == key) {
                entries.ref(i).value = value;
                return;
            }
        }
        entries.push_back({key, value});
    }

    bool get(K key, V& result) {
        for (int i = 0; i < entries.size(); i++) {
            if (entries.ref(i).key == key) {
                result = entries.ref(i).value;
                return true;
            }
        }
        return false;
    }
};

int main() {
    CustomVector<int> numbers;
    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_back(30);

    cout << "Vector: ";
    for (int i = 0; i < numbers.size(); i++)
        cout << numbers.at(i) << " ";
    cout << "\n";

    CustomMap<int, string> students;
    students.put(101, "Aman");
    students.put(102, "Ravi");

    string name;
    if (students.get(101, name))
        cout << "Map: " << name << "\n";

    students.put(101, "Shashank");
    if (students.get(101, name))
        cout << "Updated Map: " << name << "\n";

    CustomTree<int> tree;
    tree.add(50);
    tree.add(30);
    tree.add(70);

    cout << "Tree inorder: ";
    tree.display();
    cout << "\n";

    cout << "Search 30: "
         << (tree.contains(30) ? "Found" : "Not found")
         << "\n";

    return 0;
}