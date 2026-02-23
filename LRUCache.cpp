#include <iostream>
#include <unordered_map>
#include <list>

using namespace std;

class LRUCache {
private:
    int capacity;

    list<int> usageOrder;

    unordered_map<int, pair<int, list<int>::iterator>> cache;

public:
    LRUCache(int cap) {
        capacity = cap;
    }

    int get(int key) {
        if (cache.find(key) == cache.end()) {
            return -1;
        }

        usageOrder.splice(usageOrder.begin(), usageOrder, cache[key].second);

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
};

int main() {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.display();

    cache.put(2, 20);
    cache.display();

    cout << "get(1) = " << cache.get(1) << endl;
    cache.display();

    cache.put(3, 30);
    cache.display();

    cout << "get(2) = " << cache.get(2) << endl;

    return 0;
}
