#ifndef AUT_LINKED_LIST_H
#define AUT_LINKED_LIST_H

#include "Student.h"
#include <string>

/**
 * Manual SinglyLinkedList managing CourseNode* pointers via head_ and tail_.
 * Supports O(1) head/tail insertion, O(n) search/delete, and O(n) in-place reverse.
 */
class SinglyLinkedList {
private:
    CourseNode* head_;
    CourseNode* tail_;
    int count_;

    void copyFrom(const SinglyLinkedList& other) {
        CourseNode* curr = other.head_;
        while (curr != nullptr) {
            insertTail(curr->code, curr->title, curr->credits);
            curr = curr->next;
        }
    }

public:
    SinglyLinkedList() : head_(nullptr), tail_(nullptr), count_(0) {}

    ~SinglyLinkedList() {
        clear();
    }

    SinglyLinkedList(const SinglyLinkedList& other) : head_(nullptr), tail_(nullptr), count_(0) {
        copyFrom(other);
    }

    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        copyFrom(other);
        return *this;
    }

    void clear() {
        CourseNode* curr = head_;
        while (curr != nullptr) {
            CourseNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head_ = nullptr;
        tail_ = nullptr;
        count_ = 0;
    }

    /**
     * Inserts a course node at the front of the list in O(1) time.
     */
    void insertHead(const std::string& code, const std::string& title, int credits) {
        CourseNode* node = new CourseNode(code, title, credits);
        node->next = head_;
        head_ = node;
        if (tail_ == nullptr) {
            tail_ = node;
        }
        ++count_;
    }

    /**
     * Inserts a course node at the end of the list in O(1) time using tail_.
     */
    void insertTail(const std::string& code, const std::string& title, int credits) {
        CourseNode* node = new CourseNode(code, title, credits);
        if (tail_ == nullptr) {
            head_ = node;
            tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++count_;
    }

    /**
     * Searches for a course by code in O(n) time.
     */
    CourseNode* searchByCode(const std::string& code) const {
        CourseNode* curr = head_;
        while (curr != nullptr) {
            if (curr->code == code) {
                return curr;
            }
            curr = curr->next;
        }
        return nullptr;
    }

    /**
     * Deletes the first node matching code in O(n) time.
     * Optionally copies deleted node fields into outTitle/outCredits before freeing.
     */
    bool deleteByCode(const std::string& code, std::string* outTitle = nullptr, int* outCredits = nullptr) {
        if (head_ == nullptr) {
            return false;
        }
        CourseNode* prev = nullptr;
        CourseNode* curr = head_;
        while (curr != nullptr && curr->code != code) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) {
            return false;
        }
        if (outTitle != nullptr) {
            *outTitle = curr->title;
        }
        if (outCredits != nullptr) {
            *outCredits = curr->credits;
        }
        if (prev == nullptr) {
            head_ = curr->next;
        } else {
            prev->next = curr->next;
        }
        if (curr == tail_) {
            tail_ = prev;
        }
        delete curr;
        --count_;
        return true;
    }

    /**
     * Reverses the linked list in-place in O(n) time and O(1) auxiliary space.
     */
    void reverse() {
        if (head_ == nullptr || head_->next == nullptr) {
            return;
        }
        CourseNode* prev = nullptr;
        CourseNode* curr = head_;
        tail_ = head_;
        while (curr != nullptr) {
            CourseNode* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }
        head_ = prev;
    }

    const CourseNode* head() const { return head_; }
    const CourseNode* tail() const { return tail_; }
    int size() const { return count_; }
    bool isEmpty() const { return count_ == 0; }
};

#endif // AUT_LINKED_LIST_H
