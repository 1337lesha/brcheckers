#pragma once
#include <cstddef>

namespace detail {
    template <typename T>
    constexpr T&& sv_move(T& val) noexcept {
        return static_cast<T&&>(val);
    }

    template <typename T>
    constexpr T&& sv_move(T&& val) noexcept {
        return static_cast<T&&>(val);
    }
}

template <typename T>
class SimpleVector {
private:
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

    void reallocate(size_t new_cap) {
        T* new_data = new T[new_cap];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = detail::sv_move(data_[i]);
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;
    }

public:
    SimpleVector() = default;

    explicit SimpleVector(size_t initial_cap) {
        if (initial_cap > 0) reallocate(initial_cap);
    }

    ~SimpleVector() {
        delete[] data_;
    }

    SimpleVector(const SimpleVector& other) : size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ > 0) {
            data_ = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    SimpleVector& operator=(const SimpleVector& other) {
        if (this != &other) {
            T* new_data = other.capacity_ > 0 ? new T[other.capacity_] : nullptr;
            for (size_t i = 0; i < other.size_; ++i) {
                new_data[i] = other.data_[i];
            }
            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
            capacity_ = other.capacity_;
        }
        return *this;
    }

    SimpleVector(SimpleVector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    SimpleVector& operator=(SimpleVector&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    void push_back(const T& val) {
        if (size_ == capacity_) {
            T copy = val; // Защита от алиасинга вида v.push_back(v[0])
            reallocate(capacity_ == 0 ? 4 : capacity_ * 2);
            data_[size_++] = detail::sv_move(copy);
            return;
        }
        data_[size_++] = val;
    }

    void push_back(T&& val) {
        if (size_ == capacity_) {
            T temp = detail::sv_move(val);
            reallocate(capacity_ == 0 ? 4 : capacity_ * 2);
            data_[size_++] = detail::sv_move(temp);
            return;
        }
        data_[size_++] = detail::sv_move(val);
    }

    void pop_back() {
        if (size_ > 0) --size_;
    }

    void clear() { size_ = 0; }
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    T* begin() { return data_; }
    const T* begin() const { return data_; }
    T* end() { return data_ + size_; }
    const T* end() const { return data_ + size_; }
};