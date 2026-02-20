#include <iostream>
#include <unordered_map>
#include <list>
using namespace std;

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> cache;  
    unordered_map<int, list<pair<int, int>>::iterator> mp;

    int hits = 0;
    int misses = 0;

public:
    LRUCache(int cap) {
        capacity = cap;
    }

    int get(int key) {
        auto it = mp.find(key);

        if (it == mp.end()) {
            misses++;
            return -1;
        }

        hits++;

        // Move accessed node to front 
        auto node = it->second;
        int value = node->second;

        cache.erase(node);
        cache.push_front({key, value});
        mp[key] = cache.begin();

        return value;
    }

    void put(int key, int value) {
        if (capacity == 0) return;

        auto it = mp.find(key);

        if (it != mp.end()) {
            cache.erase(it->second);
        }
        else if (cache.size() == capacity) {
            auto last = cache.back();
            mp.erase(last.first);
            cache.pop_back();
        }

        cache.push_front({key, value});
        mp[key] = cache.begin();
    }

    void display() {
        cout << "Cache State (MRU → LRU): ";
        for (auto &p : cache) {
            cout << p.first << ":" << p.second << " ";
        }
        cout << endl;
    }

    void stats() {
        cout << "\nCache Hits: " << hits << endl;
        cout << "Cache Misses: " << misses << endl;

        int total = hits + misses;
        if (total > 0) {
            cout << "Hit Ratio: " << (double)hits / total << endl;
        }
        cout << endl;
    }
};

int main() {
    LRUCache lru(3);

    lru.put(1, 10);
    lru.put(2, 20);
    lru.put(3, 30);
    lru.display();

    cout << "Get 2: " << lru.get(2) << endl;
    lru.display();

    lru.put(4, 40);  
    lru.display();

    cout << "Get 1: " << lru.get(1) << endl;  
    cout << "Get 3: " << lru.get(3) << endl;

    lru.display();

    lru.stats();

    return 0;
}
