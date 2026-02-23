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

    // Nwe additions
    int hits = 0;
    int misses = 0;

public:
    LRUCache(int cap) {
        capacity = cap;
    }

    int get(int key) {
        if (cache.find(key) == cache.end()) {
            misses++;
            return -1;
        }

        usageOrder.splice(usageOrder.begin(), usageOrder, cache[key].second);

        hits++;
        return cache[key].first;
    }

    void put(int key, int value) {
        if (capacity == 0) return;

        if (cache.find(key) != cache.end()) {
            cache[key].first = value;

            usageOrder.splice(usageOrder.begin(), usageOrder, cache[key].second);
        }
        else {
            if (cache.size() == capacity) {
                int lruKey = usageOrder.back();
                usageOrder.pop_back();
                cache.erase(lruKey);
            }

            usageOrder.push_front(key);
            cache[key] = {value, usageOrder.begin()};
        }
    }

    void display() {
        cout << "Cache (MRU → LRU): ";
        for (int key : usageOrder) {
            cout << "[" << key << ":" << cache[key].first << "] ";
        }
        cout << endl;
    }

    void displayStats() {
        int total = hits + misses;
        double hitRatio = (total == 0) ? 0.0 : (double)hits / total;

        cout << "\n --- Cache Statisticss ---\n";
        cout << "Hits: " << hits << endl;
        cout << "Misses: " << misses << endl;
        cout << "Hit Ratio: " << fixed << setprecision(2)
             << hitRatio * 100 << "%\n";
        cout << "------------------------\n";
    }
};

int main() {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);

    cache.get(1);   // HIT
    cache.get(3);   // MISS
    cache.put(3, 30);  // Evicts 2
    cache.get(2);   // MISS
    cache.get(3);   // HIT

    cache.display();
    cache.displayStats();

    return 0;
}
