#ifndef AUT_DYNAMIC_ARRAY_H
#define AUT_DYNAMIC_ARRAY_H

#include "Student.h"

/**
 * Manual DynamicArray<Student> implemented with raw pointers and 2x capacity doubling.
 * Initial capacity = 2. No STL containers used.
 */
class DynamicArray {
private:
    Student* data_;
    int size_;
    int capacity_;

    void resize(int newCapacity) {
        Student* newData = new Student[newCapacity];
        for (int i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    explicit DynamicArray(int initialCapacity = 2)
        : data_(nullptr), size_(0), capacity_(initialCapacity < 2 ? 2 : initialCapacity) {
        data_ = new Student[capacity_];
    }

    ~DynamicArray() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

    DynamicArray(const DynamicArray& other)
        : data_(new Student[other.capacity_]), size_(other.size_), capacity_(other.capacity_) {
        for (int i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }
        Student* newData = new Student[other.capacity_];
        for (int i = 0; i < other.size_; ++i) {
            newData[i] = other.data_[i];
        }
        delete[] data_;
        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;
        return *this;
    }

    /**
     * Appends a student in O(1) amortized time, doubling capacity when full.
     */
    void append(const Student& student) {
        if (size_ == capacity_) {
            resize(capacity_ * 2);
        }
        data_[size_] = student;
        ++size_;
    }

    /**
     * Linear search by student ID in O(n) time. Returns index or -1 if not found.
     */
    int findById(int id) const {
        for (int i = 0; i < size_; ++i) {
            if (data_[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    /**
     * Removes a student by ID by shifting subsequent elements left.
     */
    bool removeById(int id) {
        int idx = findById(id);
        if (idx == -1) {
            return false;
        }
        for (int i = idx; i < size_ - 1; ++i) {
            data_[i] = data_[i + 1];
        }
        --size_;
        return true;
    }

    /**
     * Removes the most recently appended student (for LIFO undo).
     */
    bool removeLast() {
        if (size_ == 0) {
            return false;
        }
        --size_;
        return true;
    }

    const Student& get(int index) const {
        return data_[index];
    }

    int size() const { return size_; }
    int capacity() const { return capacity_; }
    bool isEmpty() const { return size_ == 0; }

    void clear() {
        size_ = 0;
    }
};

#endif // AUT_DYNAMIC_ARRAY_H
