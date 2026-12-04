#ifndef AUT_UNDO_STACK_H
#define AUT_UNDO_STACK_H

#include "Student.h"

/**
 * Manual LIFO UndoStack implemented with raw pointer array and top_ index.
 * Enforces deterministic overflow/underflow checks.
 */
class UndoStack {
private:
    ActionRecord* data_;
    int top_;
    int capacity_;

public:
    explicit UndoStack(int capacity = 64)
        : data_(nullptr), top_(-1), capacity_(capacity < 1 ? 1 : capacity) {
        data_ = new ActionRecord[capacity_];
    }

    ~UndoStack() {
        delete[] data_;
        data_ = nullptr;
        top_ = -1;
        capacity_ = 0;
    }

    UndoStack(const UndoStack& other)
        : data_(new ActionRecord[other.capacity_]), top_(other.top_), capacity_(other.capacity_) {
        for (int i = 0; i <= top_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    UndoStack& operator=(const UndoStack& other) {
        if (this == &other) {
            return *this;
        }
        ActionRecord* newData = new ActionRecord[other.capacity_];
        for (int i = 0; i <= other.top_; ++i) {
            newData[i] = other.data_[i];
        }
        delete[] data_;
        data_ = newData;
        top_ = other.top_;
        capacity_ = other.capacity_;
        return *this;
    }

    bool push(const ActionRecord& record) {
        if (isFull()) {
            return false;
        }
        ++top_;
        data_[top_] = record;
        return true;
    }

    bool pop(ActionRecord& outRecord) {
        if (isEmpty()) {
            return false;
        }
        outRecord = data_[top_];
        --top_;
        return true;
    }

    bool peek(ActionRecord& outRecord) const {
        if (isEmpty()) {
            return false;
        }
        outRecord = data_[top_];
        return true;
    }

    const ActionRecord& getAt(int index) const {
        return data_[index];
    }

    bool isEmpty() const { return top_ == -1; }
    bool isFull() const { return top_ == capacity_ - 1; }
    int size() const { return top_ + 1; }
    int capacity() const { return capacity_; }
    int topIndex() const { return top_; }

    void clear() {
        top_ = -1;
    }
};

#endif // AUT_UNDO_STACK_H
