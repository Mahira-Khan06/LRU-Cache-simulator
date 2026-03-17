#include <iostream>
#include <unordered_map>
#include <iomanip>
using namespace std;

template <typename K, typename V>
class LRUCache {
private:
    struct Node {
        K key;
        V value;
        Node* prev;
        Node* next;

        Node(K k, V v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<K, Node*> cache;

    Node* head;
    Node* tail;

    long long hits = 0;
    long long misses = 0;
    long long totalOperations = 0;

    void addToFront(Node* node) {
        node->next = head;
        node->prev = nullptr;

        if (head) head->prev = node;
        head = node;

        if (!tail) tail = node;
    }

    void removeNode(Node* node) {
        if (node->prev) node->prev->next = node->next;
        else head = node->next;

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        addToFront(node);
    }

    void freeMemory() {
        Node* current = head;
        while (current) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head = tail = nullptr;
        cache.clear();
    }

    void copyFrom(const LRUCache& other) {
        capacity = other.capacity;
        hits = other.hits;
        misses = other.misses;
        totalOperations = other.totalOperations;

        head = tail = nullptr;
        cache.clear();

        Node* curr = other.head;
        while (curr) {
            Node* newNode = new Node(curr->key, curr->value);
            addToFront(newNode);
            cache[newNode->key] = newNode;
            curr = curr->next;
        }
    }

public:
    LRUCache(int cap) : capacity(cap), head(nullptr), tail(nullptr) {}

    ~LRUCache() {
        freeMemory();
    }

    LRUCache(const LRUCache& other) {
        copyFrom(other);
    }

    LRUCache& operator=(const LRUCache& other) {
        if (this != &other) {
            freeMemory();
            copyFrom(other);
        }
        return *this;
    }

    // Move Constructor
    LRUCache(LRUCache&& other) noexcept {
        capacity = other.capacity;
        head = other.head;
        tail = other.tail;
        cache = move(other.cache);

        hits = other.hits;
        misses = other.misses;
        totalOperations = other.totalOperations;

        other.head = nullptr;
        other.tail = nullptr;
    }

    LRUCache& operator=(LRUCache&& other) noexcept {
        if (this != &other) {
            freeMemory();

            capacity = other.capacity;
            head = other.head;
            tail = other.tail;
            cache = move(other.cache);

            hits = other.hits;
            misses = other.misses;
            totalOperations = other.totalOperations;

            other.head = nullptr;
            other.tail = nullptr;
        }
        return *this;
    }

    V get(K key) {
        totalOperations++;

        if (capacity == 0) {
            misses++;
            return V(); 
        }

        if (cache.find(key) == cache.end()) {
            misses++;
            return V();
        }

        Node* node = cache[key];
        moveToFront(node);

        hits++;
        return node->value;
    }

    void put(K key, V value) {
        totalOperations++;

        if (capacity == 0) {
            cout << "Cache capacity is 0. Cannot insert.\n";
            return;
        }

        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            node->value = value;
            moveToFront(node);
            cout << "Updated key\n";
        }
        else {
            if (cache.size() == capacity) {
                cout << "Evicted LRU key\n";
                cache.erase(tail->key);
                Node* temp = tail;
                removeNode(tail);
                delete temp;
            }

            Node* newNode = new Node(key, value);
            addToFront(newNode);
            cache[key] = newNode;

            cout << "Inserted key\n";
        }
    }

    void clearCache() {
        freeMemory();
        hits = misses = totalOperations = 0;
        cout << "Cache cleared successfully.\n";
    }

    void display() {
        cout << "\nCache (MRU → LRU): ";
        if (!head) {
            cout << "Empty";
        } else {
            Node* curr = head;
            while (curr) {
                cout << "[" << curr->key << ":" << curr->value << "] ";
                curr = curr->next;
            }
        }
        cout << endl;
    }

    void displayStatistics() {
        cout << "\n===== Cache Statistics =====\n";
        cout << "Capacity: " << capacity << endl;
        cout << "Current Size: " << cache.size() << endl;
        cout << "Total Operations: " << totalOperations << endl;
        cout << "Hits: " << hits << endl;
        cout << "Misses: " << misses << endl;

        double hitRatio = (hits + misses == 0)
                          ? 0.0
                          : (double)hits / (hits + misses);

        cout << "Hit Ratio: "
             << fixed << setprecision(2)
             << hitRatio * 100 << "%\n";
        cout << "============================\n";
    }
};

int main() {
    int capacity;
    cout << "===== FINAL LRU Cache (GENERIC + RULE OF 5) =====\n";
    cout << "Enter capacity: ";
    cin >> capacity;

    LRUCache<int, int> cache(capacity);

    int choice, key, value;

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Put\n2. Get\n3. Display\n4. Stats\n5. Clear\n6. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cin >> key >> value;
                cache.put(key, value);
                break;

            case 2:
                cin >> key;
                cout << "Value: " << cache.get(key) << endl;
                break;

            case 3:
                cache.display();
                break;

            case 4:
                cache.displayStatistics();
                break;

            case 5:
                cache.clearCache();
                break;

            case 6:
                return 0;

            default:
                cout << "Invalid\n";
        }
    }
}
