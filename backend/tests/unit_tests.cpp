#include <cassert>
#include <iostream>
#include <string>

#include "DynamicArray.h"
#include "LinkedList.h"
#include "ServiceQueue.h"
#include "UndoStack.h"

namespace {

int g_passed = 0;
int g_failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        ++g_passed;
        std::cout << "[PASS] " << testName << "\n";
    } else {
        ++g_failed;
        std::cout << "[FAIL] " << testName << "\n";
    }
}

void testDynamicArray() {
    DynamicArray arr;
    check(arr.isEmpty() && arr.size() == 0 && arr.capacity() == 2,
          "DynamicArray: initial empty state & capacity == 2");
    check(arr.findById(999) == -1 && !arr.removeById(999) && !arr.removeLast(),
          "DynamicArray: empty search/remove underflow guards");

    arr.append({20241001, "Ahmad", "SE", 3.8});
    arr.append({20241002, "Sara", "CS", 3.9});
    check(arr.size() == 2 && arr.capacity() == 2,
          "DynamicArray: full at initial capacity 2");

    arr.append({20241003, "Omar", "Cybersecurity", 3.5});
    check(arr.size() == 3 && arr.capacity() == 4,
          "DynamicArray: manual 2x resize from 2 to 4");

    arr.append({20241004, "Lina", "AI", 3.7});
    arr.append({20241005, "Tariq", "DS", 3.6});
    check(arr.size() == 5 && arr.capacity() == 8,
          "DynamicArray: manual 2x resize from 4 to 8");

    check(arr.findById(20241003) == 2 && arr.get(2).name == "Omar",
          "DynamicArray: findById locates element accurately");
    check(arr.removeById(20241003) && arr.size() == 4 && arr.findById(20241003) == -1,
          "DynamicArray: removeById shifts elements cleanly");
}

void testLinkedList() {
    SinglyLinkedList list;
    check(list.isEmpty() && list.head() == nullptr && list.tail() == nullptr,
          "LinkedList: initial empty state");
    check(!list.deleteByCode("CS101") && list.searchByCode("CS101") == nullptr,
          "LinkedList: empty delete/search guards");

    list.insertHead("CS101", "Intro to Programming", 3);
    list.insertTail("CS201", "Data Structures", 3);
    list.insertTail("SE202", "Software Engineering", 3);
    check(list.size() == 3 && list.head()->code == "CS101" && list.tail()->code == "SE202",
          "LinkedList: insertHead & insertTail maintain head/tail pointers");

    CourseNode* found = list.searchByCode("CS201");
    check(found != nullptr && found->title == "Data Structures",
          "LinkedList: searchByCode finds middle node");

    list.reverse();
    check(list.head()->code == "SE202" && list.head()->next->code == "CS201" && list.tail()->code == "CS101",
          "LinkedList: in-place O(n) reverse() swaps head/tail & links");

    check(list.deleteByCode("CS201") && list.size() == 2 && list.searchByCode("CS201") == nullptr,
          "LinkedList: deleteByCode removes target node");
    check(list.deleteByCode("SE202") && list.deleteByCode("CS101") && list.isEmpty() && list.tail() == nullptr,
          "LinkedList: deleting all nodes resets head & tail to nullptr");
}

void testUndoStack() {
    UndoStack stack(2);
    ActionRecord rec;
    check(stack.isEmpty() && !stack.isFull(),
          "UndoStack: initial empty state");
    check(!stack.pop(rec) && !stack.peek(rec),
          "UndoStack: underflow guard on pop() and peek()");

    ActionRecord a1;
    a1.actionType = "ADD_STUDENT";
    a1.description = "Added Ahmad";
    ActionRecord a2;
    a2.actionType = "INSERT_COURSE_TAIL";
    a2.description = "Added CS201";
    ActionRecord a3;
    a3.actionType = "OVERFLOW_TEST";

    check(stack.push(a1) && stack.push(a2) && stack.isFull(),
          "UndoStack: push up to capacity == 2");
    check(!stack.push(a3),
          "UndoStack: overflow guard rejects push when full");

    check(stack.peek(rec) && rec.actionType == "INSERT_COURSE_TAIL" && stack.size() == 2,
          "UndoStack: peek returns top without removing");
    check(stack.pop(rec) && rec.actionType == "INSERT_COURSE_TAIL" && stack.size() == 1,
          "UndoStack: LIFO pop #1");
    check(stack.pop(rec) && rec.actionType == "ADD_STUDENT" && stack.isEmpty(),
          "UndoStack: LIFO pop #2 empties stack");
    check(!stack.pop(rec),
          "UndoStack: underflow guard after emptying");
}

void testServiceQueue() {
    ServiceQueue queue(2);
    ServiceTicket t;
    check(queue.isEmpty() && !queue.isFull(),
          "ServiceQueue: initial empty state");
    check(!queue.dequeue(t) && !queue.front(t),
          "ServiceQueue: underflow guard on dequeue() and front()");

    ServiceTicket t1{1, "Ahmad", "Admissions", "WAITING"};
    ServiceTicket t2{2, "Sara", "Finance", "WAITING"};
    ServiceTicket t3{3, "Omar", "Student Affairs", "WAITING"};

    check(queue.enqueue(t1) && queue.enqueue(t2) && queue.isFull(),
          "ServiceQueue: enqueue up to capacity == 2");
    check(!queue.enqueue(t3),
          "ServiceQueue: overflow guard rejects enqueue when full");

    check(queue.front(t) && t.ticketId == 1,
          "ServiceQueue: front() returns oldest ticket");
    check(queue.dequeue(t) && t.ticketId == 1 && queue.size() == 1,
          "ServiceQueue: FIFO dequeue #1");

    check(queue.enqueue(t3) && queue.isFull(),
          "ServiceQueue: circular wrap-around enqueue succeeds");
    check(queue.dequeue(t) && t.ticketId == 2,
          "ServiceQueue: FIFO dequeue #2");
    check(queue.dequeue(t) && t.ticketId == 3 && queue.isEmpty(),
          "ServiceQueue: FIFO dequeue #3 empties queue");
}

} // namespace

int main() {
    std::cout << "=== AUT Campus DS Unit Tests ===\n";
    testDynamicArray();
    testLinkedList();
    testUndoStack();
    testServiceQueue();
    std::cout << "Summary: " << g_passed << " passed, " << g_failed << " failed.\n";
    return g_failed == 0 ? 0 : 1;
}
