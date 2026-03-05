#include <iostream>
#include <unordered_map>
#include <iomanip>

using namespace std;

class LRUCache {
private:
    struct Node {
        int key;
        int value;
        Node* prev;
        Node* next;

        Node(int k, int v) {
            key = k;
            value = v;
            prev = nullptr;
            next = nullptr;
        }
    };

    int capacity;
    unordered_map<int, Node*> cache;

    Node* head;
    Node* tail;

    long long hits = 0;
    long long misses = 0;
    long long totalOperations = 0;

    void addToFront(Node* node) {
        node->next = head;
        node->prev = nullptr;

        if (head)
            head->prev = node;

        head = node;

        if (!tail)
            tail = node;
    }

    void removeNode(Node* node) {
        if (node->prev)
            node->prev->next = node->next;
        else
            head = node->next;

        if (node->next)
            node->next->prev = node->prev;
        else
            tail = node->prev;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        addToFront(node);
    }

    void copyFrom(const LRUCache& other) {
        capacity = other.capacity;
        hits = other.hits;
        misses = other.misses;
        totalOperations = other.totalOperations;

        head = tail = nullptr;
        cache.clear();

        Node* current = other.head;
        while (current) {
            Node* newNode = new Node(current->key, current->value);
            addToFront(newNode);
            cache[newNode->key] = newNode;
            current = current->next;
        }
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

public:

    LRUCache(int cap) {
        capacity = cap;
        head = nullptr;
        tail = nullptr;
    }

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

    int get(int key) {
        totalOperations++;

        if (capacity == 0) {
            misses++;
            return -1;
        }

        if (cache.find(key) == cache.end()) {
            misses++;
            return -1;
        }

        Node* node = cache[key];
        moveToFront(node);

        hits++;
        return node->value;
    }

    void put(int key, int value) {
        totalOperations++;

        if (capacity == 0) {
            cout << "Cache capacity is 0. Cannot insert.\n";
            return;
        }

        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            node->value = value;
            moveToFront(node);
            cout << "Updated key: " << key << endl;
        }
        else {
            if (cache.size() == capacity) {
                cout << "Evicted LRU key: " << tail->key << endl;
                cache.erase(tail->key);

                Node* temp = tail;
                removeNode(tail);
                delete temp;
            }

            Node* newNode = new Node(key, value);
            addToFront(newNode);
            cache[key] = newNode;

            cout << "Inserted key: " << key << endl;
        }
    }

    void clearCache() {
        freeMemory();

        hits = 0;
        misses = 0;
        totalOperations = 0;

        cout << "Cache cleared successfully.\n";
    }

    void display() {
        cout << "\nCache (MRU → LRU): ";

        if (!head) {
            cout << "Empty";
        } else {
            Node* current = head;
            while (current) {
                cout << "[" << current->key << ":" << current->value << "] ";
                current = current->next;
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

    cout << "===== LRU Cache Simulator (Manual Doubly Linked List) =====\n";
    cout << "Enter cache capacity: ";
    cin >> capacity;

    LRUCache cache(capacity);

    int choice, key, value;

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Put(key, value)\n";
        cout << "2. Get(key)\n";
        cout << "3. Display Cache\n";
        cout << "4. Display Statistics\n";
        cout << "5. Clear Cache\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter key and value: ";
                cin >> key >> value;
                cache.put(key, value);
                cache.display();
                break;

            case 2:
                cout << "Enter key: ";
                cin >> key;

                value = cache.get(key);

                if (value == -1)
                    cout << "Result: MISS (Key not found)\n";
                else
                    cout << "Result: HIT, Value = " << value << endl;

                cache.display();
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
                cout << "Exiting program...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
