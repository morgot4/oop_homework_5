#pragma once

#include <memory_resource>
#include <stdexcept>
#include <iterator>
#include <type_traits>

namespace lab {

template<typename T>
class Vector {
public:
    using allocator_type = std::pmr::polymorphic_allocator<T>;
    using value_type = T;
    using size_type = std::size_t;
    
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using ptr = T*;
        using ref = T&;
        
    private:
        ptr ptr_;
        
    public:
        Iterator() : ptr_(nullptr) {}
        explicit Iterator(ptr ptr) : ptr_(ptr) {}
        
        ref operator*() const { return *ptr_; }
        ptr operator->() const { return ptr_; }
        
        Iterator& operator++() {
            ++ptr_;
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++ptr_;
            return tmp;
        }
        
        bool operator==(const Iterator& other) const { return ptr_ == other.ptr_; }
        bool operator!=(const Iterator& other) const { return ptr_ != other.ptr_; }
    };
    
    using iterator = Iterator;

private:
    allocator_type allocator_;
    T* data_;
    size_type size_;
    size_type capacity_;
    
public:
    Vector(allocator_type alloc = {}) 
        : allocator_(alloc), data_(nullptr), size_(0), capacity_(0) {}
    
    explicit Vector(size_type count, allocator_type alloc = {})
        : allocator_(alloc), data_(nullptr), size_(count), capacity_(count) {
        if (count > 0) {
            data_ = allocator_.allocate(count);
            for (size_type i = 0; i < count; ++i) {
                std::allocator_traits<allocator_type>::construct(allocator_, data_ + i);
            }
        }
    }
    
    Vector(const Vector& other)
        : allocator_(other.allocator_), data_(nullptr), 
          size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data_ = allocator_.allocate(capacity_);
            for (size_type i = 0; i < size_; ++i) {
                std::allocator_traits<allocator_type>::construct(
                    allocator_, data_ + i, other.data_[i]);
            }
        }
    }
    
    Vector(Vector&& other) noexcept
        : allocator_(std::move(other.allocator_)), 
          data_(other.data_), 
          size_(other.size_), 
          capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    
    ~Vector() {
        if (data_) {
            for (size_type i = 0; i < size_; ++i) {
                std::allocator_traits<allocator_type>::destroy(allocator_, data_ + i);
            }
            allocator_.deallocate(data_, capacity_);
        }
    }
    
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector tmp(other);
            swap(tmp);
        }
        return *this;
    }
    
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            if (data_) {
                for (size_type i = 0; i < size_; ++i) {
                    std::allocator_traits<allocator_type>::destroy(allocator_, data_ + i);
                }
                allocator_.deallocate(data_, capacity_);
            }
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }
    
    T& operator[](size_type pos) {
        return data_[pos];
    }
    
    const T& operator[](size_type pos) const {
        return data_[pos];
    }
    
    T& at(size_type pos) {
        if (pos >= size_) {
            throw std::out_of_range("index out of range");
        }
        return data_[pos];
    }
    
    T& front() { return data_[0]; }
    T& back() { return data_[size_ - 1]; }
    T* data() noexcept { return data_; }
    
    iterator begin() noexcept { return iterator(data_); }
    iterator end() noexcept { return iterator(data_ + size_); }
    
    bool empty() const noexcept { return size_ == 0; }
    size_type size() const noexcept { return size_; }
    size_type capacity() const noexcept { return capacity_; }
    
    void reserve(size_type new_cap) {
        if (new_cap <= capacity_) return;
        
        T* new_data = allocator_.allocate(new_cap);
        for (size_type i = 0; i < size_; ++i) {
            std::allocator_traits<allocator_type>::construct(
                allocator_, new_data + i, std::move(data_[i]));
        }
        
        if (data_) {
            for (size_type i = 0; i < size_; ++i) {
                std::allocator_traits<allocator_type>::destroy(allocator_, data_ + i);
            }
            allocator_.deallocate(data_, capacity_);
        }
        
        data_ = new_data;
        capacity_ = new_cap;
    }
    
    void resize(size_type count) {
        if (count > capacity_) {
            reserve(count);
        }
        
        if (count > size_) {
            for (size_type i = size_; i < count; ++i) {
                std::allocator_traits<allocator_type>::construct(allocator_, data_ + i);
            }
        } else if (count < size_) {
            for (size_type i = count; i < size_; ++i) {
                std::allocator_traits<allocator_type>::destroy(allocator_, data_ + i);
            }
        }
        
        size_ = count;
    }
    
    void clear() noexcept {
        for (size_type i = 0; i < size_; ++i) {
            std::allocator_traits<allocator_type>::destroy(allocator_, data_ + i);
        }
        size_ = 0;
    }
    
    void push_back(const T& value) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::allocator_traits<allocator_type>::construct(
            allocator_, data_ + size_, value);
        ++size_;
    }
    
    void push_back(T&& value) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::allocator_traits<allocator_type>::construct(
            allocator_, data_ + size_, std::move(value));
        ++size_;
    }
    
    void pop_back() {
        if (size_ > 0) {
            --size_;
            std::allocator_traits<allocator_type>::destroy(allocator_, data_ + size_);
        }
    }
    
    void swap(Vector& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
};

}
