#ifndef LRUCACHE_H
#define LRUCACHE_H

#include <list>
#include <unordered_map>
#include <optional>

template <typename Key, typename Value>
class LRUCache {
public:
    LRUCache(size_t capacity);
    std::optional<Value> get(const Key& key);
    void put(const Key& key, const Value& value);

private:
    size_t capacity;
    std::list<std::pair<Key, Value>> items;
    std::unordered_map<Key, typename std::list<std::pair<Key, Value>>::iterator> cache;
};


template <typename Key, typename Value>
LRUCache<Key, Value>::LRUCache(size_t cap) : capacity(cap) {}

template <typename Key, typename Value>
std::optional<Value> LRUCache<Key, Value>::get(const Key& key) {
    auto it = cache.find(key);
    if (it == cache.end()) {
        return std::nullopt;
    }
    items.splice(items.begin(), items, it->second);
    return it->second->second;
}

template <typename Key, typename Value>
void LRUCache<Key, Value>::put(const Key& key, const Value& value) {
    auto it = cache.find(key);
    if (it != cache.end()) {
        it->second->second = value;
        items.splice(items.begin(), items, it->second);
        return;
    }

    if (items.size() == capacity) {
        Key lru_key = items.back().first;
        items.pop_back();
        cache.erase(lru_key);
    }

    items.emplace_front(key, value);
    cache[key] = items.begin();
}

#endif // LRUCACHE_H