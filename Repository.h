#pragma once
#include <vector>
// Class template that owns dynamically created records.
template <typename T>
class Repository {
private:
    std::vector<T*> items_;
public:
    Repository() = default;
    Repository(const Repository&) = delete;
    Repository& operator=(const Repository&) = delete;
    ~Repository() { for (T* item : items_) delete item; }
    void add(T* item) { items_.push_back(item); }
    T* find(int id) const {
        for (T* item : items_) if (item->getId() == id) return item;
        return nullptr;
    }
    bool remove(int id) {
        for (auto it = items_.begin(); it != items_.end(); ++it)
            if ((*it)->getId() == id) { delete *it; items_.erase(it); return true; }
        return false;
    }
    int nextId() const {
        int highest = 0;
        for (T* item : items_) if (item->getId() > highest) highest = item->getId();
        return highest + 1;
    }
    const std::vector<T*>& all() const { return items_; }
};
