# 📦 LRU Cache Simulator

## 🧠 What is this?

This project is a **Least Recently Used (LRU) Cache Simulator** implemented in C++.

An LRU Cache stores a limited number of items.
When the cache is full and a new item is added, the **least recently used item is removed**.

👉 Example:

* Accessed recently → stays
* Not used for long → gets removed

---

## ⚙️ Features

* O(1) time complexity for `get()` and `put()`
* Manual **Doubly Linked List** (no STL list)
* Fast lookup using `unordered_map`
* Automatic LRU eviction
* Hit & Miss tracking
* Cache statistics (hit ratio, operations)
* Interactive console menu
* Clear cache option
* Memory-safe (Destructor)
* Rule of 5 implemented
* Generic template (`LRUCache<K, V>`)

---

## 🏗️ How it Works

* **Hash Map** → stores key → node pointer (for fast lookup)
* **Doubly Linked List**

  * Front = Most Recently Used (MRU)
  * Back = Least Recently Used (LRU)
* When accessed → move to front
* When full → remove from back

---

## ▶️ How to Compile & Run

### 🧾 Compile

```bash
g++ -std=c++17 lru_cache.cpp -o lru
```

### ▶️ Run

```bash
./lru
```

(Windows)

```bash
lru.exe
```

---

## 🕹️ How to Use

After running, you’ll see a menu:

```
1. Put
2. Get
3. Display
4. Stats
5. Clear
6. Exit
```

### Example Usage

```
Enter capacity: 2

1 → Put → (1 10)
1 → Put → (2 20)
2 → Get → 1
```

Output:

* Cache updates automatically
* LRU items get evicted when needed

---

## 📊 Sample Output

```
Cache (MRU → LRU): [1:10] [2:20]

===== Cache Statistics =====
Hits: 1
Misses: 0
Hit Ratio: 100%
```

---

## 🎯 Why this Project?

This project demonstrates:

* Data Structures (Hash Map + DLL)
* System Design concept (Caching)
* O(1) optimization
* Memory management in C++
* Advanced C++ (Rule of 5, Templates)

---

## 🚀 Conclusion

This is a **complete and efficient LRU Cache implementation** that simulates real-world caching systems used in browsers, databases, and operating systems.

---

