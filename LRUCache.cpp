#include <iostream>
#include <unordered_map>
#include <list>
#include <iomanip>

using namespace std;

class LRUCache {
private:
    int capacity;

    list<int> usageOrder;

    unordered_map<int, pair<int, list<int>::iterator>> cache;

    long long hits = 0;
    long long misses = 0;
    long long totalOperations = 0;

public:
    LRUCache(int cap) {
        capacity = cap;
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

        usageOrder.splice(usageOrder.begin(), usageOrder, cache[key].second);

        hits++;
        return cache[key].first;
    }

    void put(int key, int value) {
        totalOperations++;

        if (capacity == 0) {
            cout << "Cache capacity is 0. Cannot insert.\n";
            return;
        }

        if (cache.find(key) != cache.end()) {
            cache[key].first = value;
            usageOrder.splice(usageOrder.begin(), usageOrder, cache[key].second);
            cout << "Updated key: " << key << endl;
        }
        else {
            if (cache.size() == capacity) {
                int lruKey = usageOrder.back();
                usageOrder.pop_back();
                cache.erase(lruKey);
                cout << "Evicted LRU key: " << lruKey << endl;
            }

            usageOrder.push_front(key);
            cache[key] = {value, usageOrder.begin()};
            cout << "Inserted key: " << key << endl;
        }
    }

    void clearCache() {
        cache.clear();
        usageOrder.clear();
        hits = 0;
        misses = 0;
        totalOperations = 0;
        cout << "Cache cleared successfully.\n";
    }

    void display() {
        cout << "\nCache (MRU → LRU): ";
        if (usageOrder.empty()) {
            cout << "Empty";
        } else {
            for (int key : usageOrder) {
                cout << "[" << key << ":" << cache[key].first << "] ";
            }
        }
        cout << endl;
    }

    void displayStatistics() {
        cout << "\n=== Cache Statisticss ===\n";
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
        cout << "=======\n";
    }
};

int main() {
    int capacity;
    cout << "=== LRU Cache Simulator ===\n";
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
