class LRUCache {
    struct DLL {
        int val;
        int key;
        DLL* prev;
        DLL* next;

        friend LRUCache;

        DLL(int val, int key): val{val}, key{key}, prev{nullptr}, next{nullptr} {}
        DLL(int val, int key, DLL* prev, DLL* next): val{val}, key{key}, prev{prev}, next{next} {}

    };

    size_t capacity;
    std::unique_ptr<DLL> front;
    std::unique_ptr<DLL> back;
    std::unordered_map<int, std::unique_ptr<DLL>> store;

    void add_to_front(DLL* node) {
        node->next = front->next;
        node->next->prev = node;
        node->prev = front.get();
        front.get()->next = node;
    }

    void move_to_front(DLL* node) {
        // Connect node->prev and node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;

        // Connect node with front
        add_to_front(node);
    }

    void expire() {
        DLL* tmp = back.get()->prev;
        back.get()->prev = tmp->prev;
        back.get()->prev->next = back.get();
        int k = tmp->key;
        store.erase(k);
    }

public:
    LRUCache(int capacity) : capacity{(size_t)capacity}, front{std::make_unique<DLL>(1,-1)}, back{std::make_unique<DLL>(1,-1)} {
        front.get()->next = back.get();
        back.get()->prev = front.get();
        store.reserve(capacity / 2);
    }
    
    int get(int key) {
        auto it = store.find(key);
        
        if (it != store.end()) {
            move_to_front(it->second.get());
            return it->second.get()->val;
        }

        return -1;
    }
    
    void put(int key, int value) {
        auto it = store.find(key);

        if (it != store.end()) {
            move_to_front(it->second.get());
            it->second.get()->val = value;
            return; // early return
        }
        if (store.size() == capacity) expire();
        
        store[key] = std::make_unique<DLL>(value, key);;
        add_to_front(store[key].get());
        
    }


};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
