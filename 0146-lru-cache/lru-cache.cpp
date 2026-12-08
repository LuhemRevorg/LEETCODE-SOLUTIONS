class LRUCache {
    class DLL {
        int val;
        int key;
        DLL* prev;
        DLL* next;

        friend LRUCache;

        DLL(int val, int key): val{val}, key{key}, prev{nullptr}, next{nullptr} {}
        DLL(int val, int key, DLL* prev, DLL* next): val{val}, key{key}, prev{prev}, next{next} {}
        
        ~DLL() {delete next;}

    };

    size_t capacity;
    DLL* front;
    DLL* back;
    std::unordered_map<int, DLL*> store;

    void add_to_front(DLL* node) {
        node->next = front->next;
        node->next->prev = node;
        node->prev = front;
        front->next = node;
    }

    void move_to_front(DLL* node) {
        // Connect node->prev and node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;

        // Connect node with front
        add_to_front(node);
    }

    void expire() {
        DLL* tmp = back->prev;
        back->prev = tmp->prev;
        back->prev->next = back;
        store.erase(tmp->key);
        tmp->next = nullptr;
        delete tmp;
    }

public:
    LRUCache(int capacity) : capacity{(size_t)capacity}, front{new DLL(-1, -1)}, back{new DLL(-1, -1)} {
        front->next = back;
        back->prev = front;
    }
    
    int get(int key) {
        auto it = store.find(key);
        
        if (it != store.end()) {
            move_to_front(it->second);
            return it->second->val;
        }

        return -1;
    }
    
    void put(int key, int value) {
        auto it = store.find(key);

        if (it != store.end()) {
            move_to_front(it->second);
            it->second->val = value;
            return; // early return
        }
        if (store.size() == capacity) expire();
        
        auto tmp = new DLL(value, key);
        add_to_front(tmp);
        store[key] = tmp;
    }

    ~LRUCache() {
        delete front;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
