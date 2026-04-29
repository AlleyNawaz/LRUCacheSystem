#include <iostream>
using namespace std;

// A simple function to print separator lines
void printLine(char c = '-', int n = 50) {
  for (int i = 0; i < n; i++)
    cout << c;
  cout << '\n';
}

// Custom simple string copy
void copyString(char *dest, const char *src) {
  int i = 0;
  while (src[i] != '\0') {
    dest[i] = src[i];
    i++;
  }
  dest[i] = '\0';
}

//  Logger System (Simplified Array Methodology)
class Logger {
  char logs[100][128]; // Fixed size array to store up to 100 log messages
  int logCount;

public:
  Logger() { logCount = 0; }

  void log(const char *message) {
    if (logCount < 100) {
      copyString(logs[logCount], message);
      logCount++;
    }
  }

  void display() {
    printLine('-');
    cout << "  SYSTEM LOGS\n";
    printLine('-');
    if (logCount == 0) {
      cout << "  (no logs)\n";
    } else {
      for (int i = 0; i < logCount; i++) {
        cout << "  [" << i + 1 << "] " << logs[i] << '\n';
      }
    }
    printLine('-');
  }
};

//  Queue System
enum OpType { OP_PUT, OP_GET, OP_DELETE };

struct BatchOp {
  OpType type;
  int key;
  int value;
};

class Queue {
  BatchOp items[100]; // Fixed size array for queue
  int frontIndex;
  int rearIndex;
  int count;

public:
  Queue() {
    frontIndex = 0;
    rearIndex = 0;
    count = 0;
  }

  void enqueue(BatchOp op) {
    if (count < 100) {
      items[rearIndex] = op;
      rearIndex = (rearIndex + 1) % 100;
      count++;
    } else {
      cout << "Queue is full!\n";
    }
  }

  bool dequeue(BatchOp &op) {
    if (count == 0)
      return false;

    op = items[frontIndex];
    frontIndex = (frontIndex + 1) % 100;
    count--;
    return true;
  }

  int size() { return count; }
  bool isEmpty() { return count == 0; }
};

//  CacheNode — Doubly Linked List node
struct CacheNode {
  int key;
  int value;
  CacheNode *prev;
  CacheNode *next;

  CacheNode(int k, int v) {
    key = k;
    value = v;
    prev = nullptr;
    next = nullptr;
  }
};

//  DoublyLinkedList — MRU at head, LRU at tail
class DoublyLinkedList {
  CacheNode *head; // Dummy head
  CacheNode *tail; // Dummy tail
  int count;

public:
  DoublyLinkedList() {
    count = 0;
    head = new CacheNode(0, 0);
    tail = new CacheNode(0, 0);
    head->next = tail;
    tail->prev = head;
  }

  // Insert right after the dummy head (Most Recently Used)
  void insertFront(CacheNode *node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
    count++;
  }

  // Unlink the node from its current position
  void removeNode(CacheNode *node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
    count--;
  }

  // Move an existing node to the front (make it MRU)
  void moveToFront(CacheNode *node) {
    removeNode(node);
    insertFront(node);
  }

  // Remove the node right before the dummy tail (Least Recently Used)
  CacheNode *removeLast() {
    if (count == 0)
      return nullptr;

    CacheNode *lruNode = tail->prev;
    removeNode(lruNode);
    return lruNode;
  }

  int size() { return count; }

  void display() {
    if (count == 0) {
      cout << "  (empty)\n";
      return;
    }

    CacheNode *current = head->next;
    int position = 1;

    while (current != tail) {
      cout << "  [" << position << "] Key=" << current->key
           << "  Value=" << current->value;
      if (position == 1)
        cout << "  <-- MRU";
      if (current->next == tail)
        cout << "  <-- LRU";
      cout << '\n';

      current = current->next;
      position++;
    }
  }
};

//  HashMap — Fixed-Size Array Methodology
struct HashBucket {
  int key;
  CacheNode *node;
  HashBucket *next; // For handling collisions

  HashBucket(int k, CacheNode *n) {
    key = k;
    node = n;
    next = nullptr;
  }
};

class HashMap {
  HashBucket *table[1000]; // Fixed size array is easier to understand than
                           // dynamic rehashing
  int count;

  // Simple modulo hashing
  int getHashIndex(int key) {
    int index = key % 1000;
    if (index < 0)
      index = -index; // Ensure positive index
    return index;
  }

public:
  HashMap() {
    count = 0;
    for (int i = 0; i < 1000; i++) {
      table[i] = nullptr;
    }
  }

  void insert(int key, CacheNode *node) {
    int index = getHashIndex(key);

    // If key already exists, just update the node pointer
    HashBucket *current = table[index];
    while (current != nullptr) {
      if (current->key == key) {
        current->node = node;
        return;
      }
      current = current->next;
    }

    // Key doesn't exist, insert at the beginning of the bucket
    HashBucket *newBucket = new HashBucket(key, node);
    newBucket->next = table[index];
    table[index] = newBucket;
    count++;
  }

  CacheNode *get(int key) {
    int index = getHashIndex(key);

    HashBucket *current = table[index];
    while (current != nullptr) {
      if (current->key == key) {
        return current->node; // Found it
      }
      current = current->next;
    }

    return nullptr; // Not found
  }

  bool remove(int key) {
    int index = getHashIndex(key);

    HashBucket *current = table[index];
    HashBucket *previous = nullptr;

    while (current != nullptr) {
      if (current->key == key) {
        if (previous == nullptr) {
          table[index] = current->next; // Remove first item in bucket
        } else {
          previous->next = current->next; // Bypass the removed item
        }
        delete current;
        count--;
        return true;
      }
      previous = current;
      current = current->next;
    }

    return false;
  }
};

//  LRUCache
class LRUCache {
  DoublyLinkedList list;
  HashMap map;
  Logger logger;

  int capacity;
  int hits;
  int misses;
  int evictions;

public:
  LRUCache(int cap) {
    capacity = (cap > 0) ? cap : 1;
    hits = 0;
    misses = 0;
    evictions = 0;
  }

  // Returns value if found, otherwise returns -1
  int get(int key) {
    CacheNode *node = map.get(key);

    if (node == nullptr) {
      misses++;
      logger.log("GET request failed (MISS)");
      return -1;
    }

    hits++;
    list.moveToFront(node); // Mark as Most Recently Used
    logger.log("GET request successful (HIT)");

    return node->value;
  }

  // Inserts new key or updates existing key
  void put(int key, int value) {
    CacheNode *existingNode = map.get(key);

    if (existingNode != nullptr) {
      // Key exists: Update value and mark as MRU
      existingNode->value = value;
      list.moveToFront(existingNode);
      logger.log("PUT request updated existing key");
      return;
    }

    // Key doesn't exist: Check capacity before inserting
    if (list.size() >= capacity) {
      CacheNode *lruNode = list.removeLast();
      map.remove(lruNode->key);
      cout << "  [EVICT] key=" << lruNode->key << " has been evicted.\n";
      logger.log("EVICTION triggered to free up space");
      delete lruNode;
      evictions++;
    }

    // Insert new node
    CacheNode *newNode = new CacheNode(key, value);
    list.insertFront(newNode);
    map.insert(key, newNode);
    logger.log("PUT request inserted new key");
  }

  // Deletes key if it exists
  bool deleteKey(int key) {
    CacheNode *node = map.get(key);

    if (node == nullptr) {
      logger.log("DELETE request failed (Key not found)");
      return false;
    }

    list.removeNode(node);
    map.remove(key);
    delete node;

    logger.log("DELETE request successful");
    return true;
  }

  void display() {
    printLine('-');
    cout << "  LRU Cache State  [Size=" << list.size()
         << " / Capacity=" << capacity << "]\n";
    printLine('-');
    list.display();
    printLine('-');
  }

  void displayStats() {
    printLine('-');
    cout << "  CACHE STATISTICS\n";
    printLine('-');
    cout << "  Capacity     : " << capacity << '\n';
    cout << "  Current size : " << list.size() << '\n';
    cout << "  Hits         : " << hits << '\n';
    cout << "  Misses       : " << misses << '\n';
    cout << "  Evictions    : " << evictions << '\n';

    int totalRequests = hits + misses;
    if (totalRequests > 0) {
      cout << "  Hit ratio    : " << (hits * 100) / totalRequests << "%\n";
    } else {
      cout << "  Hit ratio    : N/A\n";
    }
    printLine('-');
  }

  void displayLogs() { logger.display(); }

  void resize(int newCapacity) {
    if (newCapacity < 1) {
      cout << "  Invalid capacity. Must be 1 or greater.\n";
      return;
    }

    // If shrinking, we might need to evict some items
    while (list.size() > newCapacity) {
      CacheNode *lruNode = list.removeLast();
      map.remove(lruNode->key);
      delete lruNode;
      evictions++;
    }

    capacity = newCapacity;
    cout << "  Cache resized to " << newCapacity << ".\n";
    logger.log("RESIZE operation completed");
  }
};

int main() {
  printLine('=');
  cout << "  LRU CACHE SYSTEM (EASY ACADEMIC VERSION)\n";
  printLine('=');

  int initCapacity;
  cout << "  Enter cache capacity (default 4): ";
  if (!(cin >> initCapacity) || initCapacity < 1) {
    initCapacity = 4;
  }

  LRUCache cache(initCapacity);
  Queue batchQueue;

  cout << "  Cache initialized successfully with capacity " << initCapacity
       << ".\n\n";

  while (true) {
    printLine('=');
    cout << "  MAIN MENU\n";
    printLine('-');
    cout << "  1. Insert (PUT)\n";
    cout << "  2. Access (GET)\n";
    cout << "  3. Delete key\n";
    cout << "  4. Display cache\n";
    cout << "  5. Show statistics\n";
    cout << "  6. Show logs\n";
    cout << "  7. Resize cache\n";
    cout << "  8. Queue Batch Operation\n";
    cout << "  9. Process Batch Queue\n";
    cout << "  0. Exit\n";
    printLine('-');
    cout << "  Choice: ";

    int choice;
    if (!(cin >> choice)) {
      cin.clear();
      cin.ignore(1000, '\n');
      cout << "  Please enter a valid number.\n";
      continue;
    }

    if (choice == 1) {
      int key, val;
      cout << "  Enter Key: ";
      cin >> key;
      cout << "  Enter Value: ";
      cin >> val;

      cache.put(key, val);
      cout << "  Inserted successfully.\n";
      cache.display();
    } else if (choice == 2) {
      int key;
      cout << "  Enter Key: ";
      cin >> key;

      int result = cache.get(key);
      if (result == -1) {
        cout << "  Result: MISS (key not found)\n";
      } else {
        cout << "  Result: HIT (value = " << result << ")\n";
      }
      cache.display();
    } else if (choice == 3) {
      int key;
      cout << "  Enter Key to delete: ";
      cin >> key;

      if (cache.deleteKey(key)) {
        cout << "  Key deleted successfully.\n";
      } else {
        cout << "  Key not found.\n";
      }
      cache.display();
    } else if (choice == 4) {
      cache.display();
    } else if (choice == 5) {
      cache.displayStats();
    } else if (choice == 6) {
      cache.displayLogs();
    } else if (choice == 7) {
      int newCap;
      cout << "  Enter new capacity: ";
      cin >> newCap;

      cache.resize(newCap);
      cache.display();
    } else if (choice == 8) {
      int type, key, val = 0;
      cout << "  Op Type (0=PUT, 1=GET, 2=DELETE): ";
      cin >> type;
      cout << "  Key: ";
      cin >> key;

      if (type == 0) { // If it's a PUT operation, ask for value
        cout << "  Value: ";
        cin >> val;
      }

      BatchOp op;
      op.type = (OpType)type;
      op.key = key;
      op.value = val;

      batchQueue.enqueue(op);
      cout << "  Operation Queued. Current queue size: " << batchQueue.size()
           << '\n';
    } else if (choice == 9) {
      if (batchQueue.isEmpty()) {
        cout << "  Queue is empty. Nothing to process.\n";
        continue;
      }

      cout << "  Processing Batch Queue...\n";
      BatchOp op;
      while (batchQueue.dequeue(op)) {
        if (op.type == OP_PUT) {
          cout << "  -> Executing PUT (Key=" << op.key << ", Value=" << op.value
               << ")\n";
          cache.put(op.key, op.value);
        } else if (op.type == OP_GET) {
          cout << "  -> Executing GET (Key=" << op.key << ")\n";
          cache.get(op.key);
        } else if (op.type == OP_DELETE) {
          cout << "  -> Executing DELETE (Key=" << op.key << ")\n";
          cache.deleteKey(op.key);
        }
      }
      cout << "  Batch processing complete.\n";
      cache.display();
    } else if (choice == 0) {
      cache.displayStats();
      cout << "\n  Goodbye!\n";
      printLine('=');
      break;
    } else {
      cout << "  Invalid option. Try again.\n";
    }
  }

  return 0;
}