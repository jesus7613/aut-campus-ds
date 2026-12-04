#ifndef AUT_STUDENT_H
#define AUT_STUDENT_H

#include <string>

/**
 * Core student entity stored in DynamicArray and persisted in CSV.
 */
struct Student {
    int id = 0;
    std::string name;
    std::string major;
    double gpa = 0.0;
};

/**
 * Singly linked list node representing a course in a sequential study plan.
 */
struct CourseNode {
    std::string code;
    std::string title;
    int credits = 3;
    CourseNode* next = nullptr;

    CourseNode(const std::string& c, const std::string& t, int cr)
        : code(c), title(t), credits(cr), next(nullptr) {}
};

/**
 * Campus service desk ticket managed in FIFO ServiceQueue.
 */
struct ServiceTicket {
    int ticketId = 0;
    std::string studentName;
    std::string desk;
    std::string status;
};

/**
 * Immutable snapshot of a mutating operation for LIFO UndoStack rollback.
 */
struct ActionRecord {
    std::string actionType;
    std::string description;
    Student studentData;
    std::string courseCode;
    std::string courseTitle;
    int courseCredits = 0;
    ServiceTicket ticketData;
};

#endif // AUT_STUDENT_H
