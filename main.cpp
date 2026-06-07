#include <iostream>
#include <vector>
#include <utility>
#include <functional>
#include <stdexcept>

template<typename K, typename V>
class HashTable {
private:
    struct Node {
        K key;
        V value;
        Node* next;
        Node(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    };

    std::vector<Node*> buckets;   
    size_t numElements;           
    float maxLoadFactor;          

    size_t hash(const K& key) const {
        return std::hash<K>{}(key) % buckets.size();
    }

    void rehash(size_t newSize) {
        std::vector<Node*> newBuckets(newSize, nullptr);
        for (Node* head : buckets) {
            Node* current = head;
            while (current) {
                Node* next = current->next;
                size_t idx = std::hash<K>{}(current->key) % newSize;
                current->next = newBuckets[idx];
                newBuckets[idx] = current;
                current = next;
            }
        }
        buckets.swap(newBuckets);
    }

public:
    HashTable(size_t initialCapacity = 16, float loadFactor = 0.75f)
        : buckets(initialCapacity, nullptr), numElements(0), maxLoadFactor(loadFactor) {}

    ~HashTable() {
        clear();
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insert(const K& key, const V& value) {
        size_t idx = hash(key);
        Node* current = buckets[idx];
        while (current) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }
        Node* newNode = new Node(key, value);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        ++numElements;

        if (static_cast<float>(numElements) / buckets.size() > maxLoadFactor) {
            rehash(buckets.size() * 2);
        }
    }

    bool erase(const K& key) {
        size_t idx = hash(key);
        Node* prev = nullptr;
        Node* current = buckets[idx];
        while (current) {
            if (current->key == key) {
                if (prev) {
                    prev->next = current->next;
                }
                else {
                    buckets[idx] = current->next;
                }
                delete current;
                --numElements;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    bool find(const K& key, V& value) const {
        size_t idx = hash(key);
        Node* current = buckets[idx];
        while (current) {
            if (current->key == key) {
                value = current->value;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void clear() {
        for (Node*& head : buckets) {
            Node* current = head;
            while (current) {
                Node* next = current->next;
                delete current;
                current = next;
            }
            head = nullptr;
        }
        numElements = 0;
    }

    bool empty() const {
        return numElements == 0;
    }

    class iterator {
    private:
        const HashTable* table;
        size_t bucketIdx;
        Node* currentNode;

        void advanceToNextValid() {

            if (currentNode && currentNode->next) {
                currentNode = currentNode->next;
                return;
            }
            if (table) {
                for (size_t i = bucketIdx + 1; i < table->buckets.size(); ++i) {
                    if (table->buckets[i]) {
                        bucketIdx = i;
                        currentNode = table->buckets[i];
                        return;
                    }
                }
            }

            bucketIdx = table ? table->buckets.size() : 0;
            currentNode = nullptr;
        }
        public:
        iterator(const HashTable* tbl, bool begin = true) : table(tbl) {
            if (!table || table->empty() || !begin) {

                bucketIdx = table ? table->buckets.size() : 0;
                currentNode = nullptr;
                return;
            }
            for (size_t i = 0; i < table->buckets.size(); ++i) {
                if (table->buckets[i]) {
                    bucketIdx = i;
                    currentNode = table->buckets[i];
                    return;
                }
            }
            bucketIdx = table->buckets.size();
            currentNode = nullptr;
        }

        bool operator==(const iterator& other) const {
            return table == other.table && bucketIdx == other.bucketIdx && currentNode == other.currentNode;
        }
        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }

        std::pair<const K&, const V&> operator*() const {
            if (!currentNode) throw std::runtime_error("Dereferencing end iterator");
            return { currentNode->key, currentNode->value };
        }

        iterator& operator++() {
            if (!table || bucketIdx >= table->buckets.size()) {
                throw std::runtime_error("Incrementing end iterator");
            }
            advanceToNextValid();
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
    };

    iterator begin() const {
        return iterator(this, true);
    }

    iterator end() const {
        return iterator(this, false);
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    HashTable<int, std::string> table;

    table.insert(1, "один");
    table.insert(2, "два");
    table.insert(3, "три");

    std::string value;
    if (table.find(2, value)) {
        std::cout << "Ключ 2: " << value << std::endl;
    }

    for (auto it = table.begin(); it != table.end(); ++it) {
        auto pair = *it;
        std::cout << pair.first << " -> " << pair.second << std::endl;
    }

    table.erase(2);

    std::cout << "Пусто? " << (table.empty() ? "да" : "нет") << std::endl;
    table.clear();
    std::cout << "После очистки пусто? " << (table.empty() ? "да" : "нет") << std::endl;

    return 0;
}
