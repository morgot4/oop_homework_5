#pragma once

#include <memory_resource>
#include <map>
#include <iostream>

namespace lab {

class CustomMemoryResource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* ptr;
        size_t size;
        size_t alignment;
    };
    
    std::map<void*, BlockInfo> allocated_blocks_;
    std::map<size_t, std::vector<void*>> free_blocks_;
    
    size_t total_allocated_ = 0;
    size_t total_deallocated_ = 0;
    
public:
    CustomMemoryResource() {}
    
    ~CustomMemoryResource() {
        for (auto& [ptr, info] : allocated_blocks_) {
            ::operator delete(ptr);
        }
        
        for (auto& [size, blocks] : free_blocks_) {
            for (void* ptr : blocks) {
                ::operator delete(ptr);
            }
        }
    }
    
    size_t get_total_allocated() const { return total_allocated_; }
    size_t get_total_deallocated() const { return total_deallocated_; }
    size_t get_active_blocks_count() const { return allocated_blocks_.size(); }
    
protected:
    void* do_allocate(size_t bytes, size_t alignment) override {
        void* ptr = nullptr;
        
        auto it = free_blocks_.find(bytes);
        if (it != free_blocks_.end() && !it->second.empty()) {
            ptr = it->second.back();
            it->second.pop_back();
            if (it->second.empty()) {
                free_blocks_.erase(it);
            }
        } else {
            ptr = ::operator new(bytes);
        }
        
        BlockInfo info;
        info.ptr = ptr;
        info.size = bytes;
        info.alignment = alignment;
        allocated_blocks_[ptr] = info;
        total_allocated_ += bytes;
        
        return ptr;
    }
    
    void do_deallocate(void* ptr, size_t bytes, size_t) override {
        auto it = allocated_blocks_.find(ptr);
        if (it == allocated_blocks_.end()) {
            return;
        }
        
        allocated_blocks_.erase(it);
        total_deallocated_ += bytes;
        free_blocks_[bytes].push_back(ptr);
    }
    
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }
};
}
