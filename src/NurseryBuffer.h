#pragma once

#include <cstddef>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class NurseryBuffer {
    // ── Обмеження на параметр типу T через static_assert ──
    static_assert(std::is_object_v<T>,
                  "NurseryBuffer<T>: T must be a valid object type (not void, reference, or function)");
    static_assert(!std::is_const_v<T>,
                  "NurseryBuffer<T>: T cannot be const-qualified");
    static_assert(std::is_nothrow_destructible_v<T>,
                  "NurseryBuffer<T>: T must be nothrow-destructible for exception safety");

public:
    using value_type      = T;
    using size_type       = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference       = T&;
    using const_reference = const T&;
    using pointer         = T*;
    using const_pointer   = const T*;
    using iterator        = T*;
    using const_iterator  = const T*;

private:
    pointer data_       = nullptr;
    size_type size_     = 0;
    size_type capacity_ = 0;

    static pointer allocateRaw(size_type count) {
        return static_cast<pointer>(::operator new(count * sizeof(T)));
    }

    static void deallocateRaw(pointer ptr) noexcept {
        ::operator delete(ptr);
    }

    static void destroyRange(pointer ptr, size_type count) noexcept {
        for (size_type i = count; i > 0; --i) {
            ptr[i - 1].~T();
        }
    }

    void reallocate(size_type newCapacity) {
        pointer newData = allocateRaw(newCapacity);
        size_type moved = 0;

        try {
            for (; moved < size_; ++moved) {
                // Розгалуження на етапі компіляції (if constexpr):
                // переміщуємо, якщо move-конструктор noexcept або тип некопійований (як unique_ptr),
                // інакше виконуємо безпечне копіювання для забезпечення strong exception guarantee.
                if constexpr (std::is_nothrow_move_constructible_v<T> || !std::is_copy_constructible_v<T>) {
                    new (newData + moved) T(std::move(data_[moved]));
                } else {
                    new (newData + moved) T(data_[moved]);
                }
            }
        } catch (...) {
            destroyRange(newData, moved);
            deallocateRaw(newData);
            throw;
        }

        destroyRange(data_, size_);
        deallocateRaw(data_);

        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    // ── Конструктори за замовчуванням та з початковою місткістю ──
    NurseryBuffer() noexcept = default;

    explicit NurseryBuffer(size_type initialCapacity) {
        if (initialCapacity > 0) {
            data_ = allocateRaw(initialCapacity);
            capacity_ = initialCapacity;
        }
    }

    // ── 1. Деструктор ──
    ~NurseryBuffer() noexcept {
        destroyRange(data_, size_);
        deallocateRaw(data_);
    }

    // ── 2. Конструктор копіювання ──
    NurseryBuffer(const NurseryBuffer& other) {
        static_assert(std::is_copy_constructible_v<T>,
                      "NurseryBuffer<T>: copy constructor requires T to be copy-constructible");
        if (other.size_ > 0) {
            pointer newData = allocateRaw(other.size_);
            size_type constructed = 0;
            try {
                for (; constructed < other.size_; ++constructed) {
                    new (newData + constructed) T(other.data_[constructed]);
                }
            } catch (...) {
                destroyRange(newData, constructed);
                deallocateRaw(newData);
                throw;
            }
            data_ = newData;
            size_ = other.size_;
            capacity_ = other.size_;
        }
    }

    // ── 3. Оператор копіювального присвоювання (ідіома copy-and-swap) ──
    NurseryBuffer& operator=(const NurseryBuffer& other) {
        if (this != &other) {
            NurseryBuffer temp(other);
            swap(temp);
        }
        return *this;
    }

    // ── 4. Переміщувальний конструктор ──
    NurseryBuffer(NurseryBuffer&& other) noexcept
        : data_(std::exchange(other.data_, nullptr)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {}

    // ── 5. Переміщувальний оператор присвоювання ──
    NurseryBuffer& operator=(NurseryBuffer&& other) noexcept {
        if (this != &other) {
            destroyRange(data_, size_);
            deallocateRaw(data_);

            data_     = std::exchange(other.data_, nullptr);
            size_     = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
        }
        return *this;
    }

    void swap(NurseryBuffer& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    // ── Розділення розміру (size) та місткості (capacity) ──
    size_type size() const noexcept     { return size_; }
    size_type capacity() const noexcept { return capacity_; }
    bool empty() const noexcept         { return size_ == 0; }

    void reserve(size_type newCapacity) {
        if (newCapacity <= capacity_) {
            return;
        }
        reallocate(newCapacity);
    }

    void shrink_to_fit() {
        if (size_ < capacity_) {
            if (size_ == 0) {
                deallocateRaw(data_);
                data_ = nullptr;
                capacity_ = 0;
            } else {
                reallocate(size_);
            }
        }
    }

    void clear() noexcept {
        destroyRange(data_, size_);
        size_ = 0;
    }

    // ── Додавання та видалення елементів ──
    template <typename... Args>
    reference emplace_back(Args&&... args) {
        static_assert(std::is_constructible_v<T, Args...>,
                      "NurseryBuffer::emplace_back: T cannot be constructed from given arguments");
        if (size_ == capacity_) {
            size_type nextCap = (capacity_ == 0) ? 4 : capacity_ * 2;
            reallocate(nextCap);
        }
        new (data_ + size_) T(std::forward<Args>(args)...);
        ++size_;
        return data_[size_ - 1];
    }

    void push_back(const T& value) {
        emplace_back(value);
    }

    void push_back(T&& value) {
        emplace_back(std::move(value));
    }

    void pop_back() {
        if (empty()) {
            throw std::out_of_range("NurseryBuffer::pop_back: buffer is empty");
        }
        --size_;
        data_[size_].~T();
    }

    // ── Індексація ──
    reference operator[](size_type index) noexcept             { return data_[index]; }
    const_reference operator[](size_type index) const noexcept { return data_[index]; }

    reference at(size_type index) {
        if (index >= size_) {
            throw std::out_of_range("NurseryBuffer::at: index out of range");
        }
        return data_[index];
    }

    const_reference at(size_type index) const {
        if (index >= size_) {
            throw std::out_of_range("NurseryBuffer::at: index out of range");
        }
        return data_[index];
    }

    // ── Ітератори ──
    iterator begin() noexcept              { return data_; }
    iterator end() noexcept                { return data_ + size_; }
    const_iterator begin() const noexcept  { return data_; }
    const_iterator end() const noexcept    { return data_ + size_; }
    const_iterator cbegin() const noexcept { return data_; }
    const_iterator cend() const noexcept   { return data_ + size_; }
};