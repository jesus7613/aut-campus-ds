#ifndef AUT_SERVICE_QUEUE_H
#define AUT_SERVICE_QUEUE_H

#include "Student.h"

/**
 * Manual FIFO circular ServiceQueue using front_ and rear_ indices.
 * Models AUT campus service desks (Admissions, Finance, Student Affairs).
 */
class ServiceQueue {
private:
    ServiceTicket* data_;
    int front_;
    int rear_;
    int count_;
    int capacity_;

public:
    explicit ServiceQueue(int capacity = 32)
        : data_(nullptr), front_(0), rear_(-1), count_(0), capacity_(capacity < 1 ? 1 : capacity) {
        data_ = new ServiceTicket[capacity_];
    }

    ~ServiceQueue() {
        delete[] data_;
        data_ = nullptr;
        front_ = 0;
        rear_ = -1;
        count_ = 0;
        capacity_ = 0;
    }

    ServiceQueue(const ServiceQueue& other)
        : data_(new ServiceTicket[other.capacity_]),
          front_(other.front_),
          rear_(other.rear_),
          count_(other.count_),
          capacity_(other.capacity_) {
        for (int i = 0; i < capacity_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    ServiceQueue& operator=(const ServiceQueue& other) {
        if (this == &other) {
            return *this;
        }
        ServiceTicket* newData = new ServiceTicket[other.capacity_];
        for (int i = 0; i < other.capacity_; ++i) {
            newData[i] = other.data_[i];
        }
        delete[] data_;
        data_ = newData;
        front_ = other.front_;
        rear_ = other.rear_;
        count_ = other.count_;
        capacity_ = other.capacity_;
        return *this;
    }

    bool enqueue(const ServiceTicket& ticket) {
        if (isFull()) {
            return false;
        }
        rear_ = (rear_ + 1) % capacity_;
        data_[rear_] = ticket;
        ++count_;
        return true;
    }

    bool dequeue(ServiceTicket& outTicket) {
        if (isEmpty()) {
            return false;
        }
        outTicket = data_[front_];
        front_ = (front_ + 1) % capacity_;
        --count_;
        if (count_ == 0) {
            front_ = 0;
            rear_ = -1;
        }
        return true;
    }

    bool front(ServiceTicket& outTicket) const {
        if (isEmpty()) {
            return false;
        }
        outTicket = data_[front_];
        return true;
    }

    /**
     * Re-inserts a ticket at the front of the queue (used for LIFO undo of dequeue).
     */
    bool prependFront(const ServiceTicket& ticket) {
        if (isFull()) {
            return false;
        }
        if (isEmpty()) {
            front_ = 0;
            rear_ = 0;
            data_[0] = ticket;
        } else {
            front_ = (front_ - 1 + capacity_) % capacity_;
            data_[front_] = ticket;
        }
        ++count_;
        return true;
    }

    /**
     * Removes the most recently enqueued ticket from the rear (used for LIFO undo of enqueue).
     */
    bool removeRear() {
        if (isEmpty()) {
            return false;
        }
        rear_ = (rear_ - 1 + capacity_) % capacity_;
        --count_;
        if (count_ == 0) {
            front_ = 0;
            rear_ = -1;
        }
        return true;
    }

    const ServiceTicket& getAtLogical(int offset) const {
        int idx = (front_ + offset) % capacity_;
        return data_[idx];
    }

    bool isEmpty() const { return count_ == 0; }
    bool isFull() const { return count_ == capacity_; }
    int size() const { return count_; }
    int capacity() const { return capacity_; }
    int frontIndex() const { return front_; }
    int rearIndex() const { return rear_; }

    void clear() {
        front_ = 0;
        rear_ = -1;
        count_ = 0;
    }
};

#endif // AUT_SERVICE_QUEUE_H
