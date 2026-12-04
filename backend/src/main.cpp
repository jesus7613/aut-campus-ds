#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "DynamicArray.h"
#include "LinkedList.h"
#include "ServiceQueue.h"
#include "Student.h"
#include "UndoStack.h"
#include "httplib.h"

namespace {

const char* CSV_PATH = "data/aut_students.csv";

DynamicArray g_students(2);
SinglyLinkedList g_courses;
UndoStack g_undoStack(64);
ServiceQueue g_serviceQueue(32);
int g_nextTicketId = 101;

std::string jsonEscape(const std::string& s) {
    std::string out;
    for (std::size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '"') out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out += c;
    }
    return out;
}

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) {
        --end;
    }
    return s.substr(start, end - start);
}

/**
 * Extracts a string or numeric value for a given key from a flat JSON body.
 */
std::string extractJsonField(const std::string& json, const std::string& key) {
    std::string needle = "\"" + key + "\"";
    std::size_t pos = json.find(needle);
    if (pos == std::string::npos) return "";
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return "";
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t')) ++pos;
    if (pos >= json.size()) return "";

    if (json[pos] == '"') {
        ++pos;
        std::string val;
        while (pos < json.size() && json[pos] != '"') {
            if (json[pos] == '\\' && pos + 1 < json.size()) {
                ++pos;
            }
            val += json[pos];
            ++pos;
        }
        return val;
    }

    std::size_t end = pos;
    while (end < json.size() && json[end] != ',' && json[end] != '}' && json[end] != ' ') {
        ++end;
    }
    return trim(json.substr(pos, end - pos));
}

bool saveStudentsToCsv() {
    std::ofstream ofs(CSV_PATH);
    if (!ofs.is_open()) return false;
    ofs << "id,name,major,gpa\n";
    for (int i = 0; i < g_students.size(); ++i) {
        const Student& s = g_students.get(i);
        ofs << s.id << "," << s.name << "," << s.major << "," << s.gpa << "\n";
    }
    return true;
}

void loadStudentsFromCsv() {
    std::ifstream ifs(CSV_PATH);
    if (!ifs.is_open()) return;
    std::string line;
    bool isHeader = true;
    while (std::getline(ifs, line)) {
        line = trim(line);
        if (line.empty()) continue;
        if (isHeader) {
            isHeader = false;
            continue;
        }
        std::istringstream iss(line);
        std::string idStr, name, major, gpaStr;
        if (std::getline(iss, idStr, ',') &&
            std::getline(iss, name, ',') &&
            std::getline(iss, major, ',') &&
            std::getline(iss, gpaStr)) {
            Student s;
            s.id = std::atoi(idStr.c_str());
            s.name = trim(name);
            s.major = trim(major);
            s.gpa = std::atof(gpaStr.c_str());
            if (s.id > 0 && g_students.findById(s.id) == -1) {
                g_students.append(s);
            }
        }
    }
}

void seedDefaultData() {
    g_courses.insertTail("CS101", "Structured Programming", 3);
    g_courses.insertTail("CS201", "Data Structures & Algorithms", 3);
    g_courses.insertTail("SE202", "Web Applications Engineering", 3);
    g_courses.insertTail("CS301", "Database Management Systems", 3);

    g_serviceQueue.enqueue({g_nextTicketId++, "Ahmad Al-Manaseer", "Admissions", "WAITING"});
    g_serviceQueue.enqueue({g_nextTicketId++, "Sara Al-Momani", "Finance", "WAITING"});
}

std::string buildStudentsJson() {
    std::ostringstream oss;
    oss << "{\"size\":" << g_students.size()
        << ",\"capacity\":" << g_students.capacity()
        << ",\"students\":[";
    for (int i = 0; i < g_students.size(); ++i) {
        const Student& s = g_students.get(i);
        if (i > 0) oss << ",";
        oss << "{\"index\":" << i
            << ",\"id\":" << s.id
            << ",\"name\":\"" << jsonEscape(s.name) << "\""
            << ",\"major\":\"" << jsonEscape(s.major) << "\""
            << ",\"gpa\":" << s.gpa << "}";
    }
    oss << "]}";
    return oss.str();
}

std::string buildCoursesJson(const std::string& highlightCode = "") {
    std::ostringstream oss;
    oss << "{\"size\":" << g_courses.size()
        << ",\"headCode\":\"" << (g_courses.head() ? jsonEscape(g_courses.head()->code) : "NULL") << "\""
        << ",\"tailCode\":\"" << (g_courses.tail() ? jsonEscape(g_courses.tail()->code) : "NULL") << "\""
        << ",\"highlightCode\":\"" << jsonEscape(highlightCode) << "\""
        << ",\"courses\":[";
    const CourseNode* curr = g_courses.head();
    int idx = 0;
    while (curr != nullptr) {
        if (idx > 0) oss << ",";
        oss << "{\"index\":" << idx
            << ",\"code\":\"" << jsonEscape(curr->code) << "\""
            << ",\"title\":\"" << jsonEscape(curr->title) << "\""
            << ",\"credits\":" << curr->credits
            << ",\"nextCode\":\"" << (curr->next ? jsonEscape(curr->next->code) : "NULL") << "\"}";
        curr = curr->next;
        ++idx;
    }
    oss << "]}";
    return oss.str();
}

std::string buildUndoJson() {
    std::ostringstream oss;
    oss << "{\"size\":" << g_undoStack.size()
        << ",\"capacity\":" << g_undoStack.capacity()
        << ",\"topIndex\":" << g_undoStack.topIndex()
        << ",\"records\":[";
    for (int i = g_undoStack.size() - 1; i >= 0; --i) {
        const ActionRecord& r = g_undoStack.getAt(i);
        if (i < g_undoStack.size() - 1) oss << ",";
        oss << "{\"index\":" << i
            << ",\"actionType\":\"" << jsonEscape(r.actionType) << "\""
            << ",\"description\":\"" << jsonEscape(r.description) << "\"}";
    }
    oss << "]}";
    return oss.str();
}

std::string buildQueueJson() {
    std::ostringstream oss;
    oss << "{\"size\":" << g_serviceQueue.size()
        << ",\"capacity\":" << g_serviceQueue.capacity()
        << ",\"frontIndex\":" << g_serviceQueue.frontIndex()
        << ",\"rearIndex\":" << g_serviceQueue.rearIndex()
        << ",\"tickets\":[";
    for (int i = 0; i < g_serviceQueue.size(); ++i) {
        const ServiceTicket& t = g_serviceQueue.getAtLogical(i);
        if (i > 0) oss << ",";
        oss << "{\"position\":" << i
            << ",\"ticketId\":" << t.ticketId
            << ",\"studentName\":\"" << jsonEscape(t.studentName) << "\""
            << ",\"desk\":\"" << jsonEscape(t.desk) << "\""
            << ",\"status\":\"" << jsonEscape(t.status) << "\"}";
    }
    oss << "]}";
    return oss.str();
}

std::string runEmbeddedUnitTestsJson() {
    int passed = 0;
    int failed = 0;
    std::ostringstream results;
    auto record = [&](bool ok, const std::string& name) {
        if (passed + failed > 0) results << ",";
        if (ok) ++passed; else ++failed;
        results << "{\"name\":\"" << jsonEscape(name) << "\",\"passed\":" << (ok ? "true" : "false") << "}";
    };

    // DynamicArray tests
    {
        DynamicArray da(2);
        record(da.isEmpty() && da.capacity() == 2, "DynamicArray: Initial capacity is 2 and empty");
        da.append({1, "A", "SE", 3.5});
        da.append({2, "B", "CS", 3.6});
        da.append({3, "C", "AI", 3.7});
        record(da.size() == 3 && da.capacity() == 4, "DynamicArray: Manual 2x resize (2 -> 4)");
        record(da.findById(2) == 1 && da.findById(99) == -1, "DynamicArray: ID search hit & miss");
        record(da.removeById(2) && da.size() == 2 && da.findById(2) == -1, "DynamicArray: Delete & shift");
    }

    // LinkedList tests
    {
        SinglyLinkedList ll;
        record(ll.isEmpty() && !ll.deleteByCode("NONE"), "LinkedList: Empty delete underflow guard");
        ll.insertHead("CS101", "Prog", 3);
        ll.insertTail("CS201", "DS", 3);
        ll.insertTail("SE202", "Web", 3);
        ll.reverse();
        record(ll.head()->code == "SE202" && ll.tail()->code == "CS101", "LinkedList: O(n) in-place reverse()");
        record(ll.deleteByCode("CS201") && ll.size() == 2, "LinkedList: Delete middle node by code");
    }

    // UndoStack tests
    {
        UndoStack st(2);
        ActionRecord out;
        record(!st.pop(out) && !st.peek(out), "UndoStack: Empty pop/peek underflow guard");
        ActionRecord a1{"ADD", "One", {}, "", "", 0, {}};
        ActionRecord a2{"DEL", "Two", {}, "", "", 0, {}};
        ActionRecord a3{"OVF", "Three", {}, "", "", 0, {}};
        bool pushOk = st.push(a1) && st.push(a2);
        bool ovfBlocked = !st.push(a3);
        record(pushOk && ovfBlocked, "UndoStack: Full capacity overflow guard");
        record(st.pop(out) && out.actionType == "DEL" && st.pop(out) && out.actionType == "ADD", "UndoStack: LIFO pop order");
    }

    // ServiceQueue tests
    {
        ServiceQueue sq(2);
        ServiceTicket out;
        record(!sq.dequeue(out) && !sq.front(out), "ServiceQueue: Empty dequeue/front underflow guard");
        bool enqOk = sq.enqueue({1, "S1", "Admissions", "WAITING"}) && sq.enqueue({2, "S2", "Finance", "WAITING"});
        bool ovfBlocked = !sq.enqueue({3, "S3", "Affairs", "WAITING"});
        record(enqOk && ovfBlocked, "ServiceQueue: Full capacity overflow guard");
        record(sq.dequeue(out) && out.ticketId == 1 && sq.enqueue({3, "S3", "Affairs", "WAITING"}),
               "ServiceQueue: FIFO dequeue + circular wrap-around");
    }

    std::ostringstream oss;
    oss << "{\"passed\":" << passed
        << ",\"failed\":" << failed
        << ",\"total\":" << (passed + failed)
        << ",\"tests\":[" << results.str() << "]}";
    return oss.str();
}

} // namespace

int main() {
    loadStudentsFromCsv();
    seedDefaultData();

    httplib::Server svr;
    svr.set_mount_point("/", "frontend");

    svr.Get("/api/students", [](const httplib::Request& req, httplib::Response& res) {
        std::string idParam = req.get_param_value("id");
        if (!idParam.empty()) {
            int targetId = std::atoi(idParam.c_str());
            int idx = g_students.findById(targetId);
            if (idx == -1) {
                res.status = 404;
                res.set_content("{\"found\":false,\"error\":\"Student ID not found\"}", "application/json; charset=utf-8");
                return;
            }
            const Student& s = g_students.get(idx);
            std::ostringstream oss;
            oss << "{\"found\":true,\"index\":" << idx
                << ",\"student\":{\"id\":" << s.id
                << ",\"name\":\"" << jsonEscape(s.name) << "\""
                << ",\"major\":\"" << jsonEscape(s.major) << "\""
                << ",\"gpa\":" << s.gpa << "}}";
            res.set_content(oss.str(), "application/json; charset=utf-8");
            return;
        }
        res.set_content(buildStudentsJson(), "application/json; charset=utf-8");
    });

    svr.Post("/api/students", [](const httplib::Request& req, httplib::Response& res) {
        std::string action = extractJsonField(req.body, "action");
        if (action == "delete") {
            int id = std::atoi(extractJsonField(req.body, "id").c_str());
            int idx = g_students.findById(id);
            if (idx == -1) {
                res.status = 404;
                res.set_content("{\"error\":\"Student ID not found\"}", "application/json; charset=utf-8");
                return;
            }
            Student removed = g_students.get(idx);
            g_students.removeById(id);
            saveStudentsToCsv();
            ActionRecord rec{"DELETE_STUDENT", "Deleted student " + removed.name, removed, "", "", 0, {}};
            g_undoStack.push(rec);
            res.set_content(buildStudentsJson(), "application/json; charset=utf-8");
            return;
        }

        int id = std::atoi(extractJsonField(req.body, "id").c_str());
        std::string name = extractJsonField(req.body, "name");
        std::string major = extractJsonField(req.body, "major");
        double gpa = std::atof(extractJsonField(req.body, "gpa").c_str());

        if (id <= 0 || name.empty() || major.empty() || gpa < 0.0 || gpa > 4.0) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid student fields (id > 0, name, major, gpa 0.0-4.0)\"}", "application/json; charset=utf-8");
            return;
        }
        if (g_students.findById(id) != -1) {
            res.status = 400;
            res.set_content("{\"error\":\"Duplicate Student ID\"}", "application/json; charset=utf-8");
            return;
        }

        Student s{id, name, major, gpa};
        g_students.append(s);
        saveStudentsToCsv();

        ActionRecord rec{"ADD_STUDENT", "Added student " + name + " (" + std::to_string(id) + ")", s, "", "", 0, {}};
        g_undoStack.push(rec);

        res.status = 201;
        res.set_content(buildStudentsJson(), "application/json; charset=utf-8");
    });

    svr.Get("/api/courses", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(buildCoursesJson(), "application/json; charset=utf-8");
    });

    svr.Post("/api/courses", [](const httplib::Request& req, httplib::Response& res) {
        std::string action = extractJsonField(req.body, "action");
        std::string code = extractJsonField(req.body, "code");
        std::string title = extractJsonField(req.body, "title");
        std::string creditsStr = extractJsonField(req.body, "credits");
        int credits = creditsStr.empty() ? 3 : std::atoi(creditsStr.c_str());

        if (action == "reverse") {
            g_courses.reverse();
            ActionRecord rec{"REVERSE_COURSES", "Reversed course linked list", {}, "", "", 0, {}};
            g_undoStack.push(rec);
            res.set_content(buildCoursesJson(), "application/json; charset=utf-8");
            return;
        }

        if (action == "search") {
            CourseNode* node = g_courses.searchByCode(code);
            if (!node) {
                res.status = 404;
                res.set_content("{\"found\":false,\"error\":\"Course code not found\"}", "application/json; charset=utf-8");
                return;
            }
            res.set_content(buildCoursesJson(code), "application/json; charset=utf-8");
            return;
        }

        if (action == "delete") {
            std::string deletedTitle;
            int deletedCredits = 0;
            if (!g_courses.deleteByCode(code, &deletedTitle, &deletedCredits)) {
                res.status = 404;
                res.set_content("{\"error\":\"Course code not found\"}", "application/json; charset=utf-8");
                return;
            }
            ActionRecord rec{"DELETE_COURSE", "Deleted course " + code, {}, code, deletedTitle, deletedCredits, {}};
            g_undoStack.push(rec);
            res.set_content(buildCoursesJson(), "application/json; charset=utf-8");
            return;
        }

        if (code.empty() || title.empty()) {
            res.status = 400;
            res.set_content("{\"error\":\"Course code and title are required\"}", "application/json; charset=utf-8");
            return;
        }
        if (g_courses.searchByCode(code) != nullptr) {
            res.status = 400;
            res.set_content("{\"error\":\"Course code already exists\"}", "application/json; charset=utf-8");
            return;
        }

        if (action == "insert_head") {
            g_courses.insertHead(code, title, credits);
            ActionRecord rec{"INSERT_COURSE_HEAD", "Inserted " + code + " at HEAD", {}, code, title, credits, {}};
            g_undoStack.push(rec);
        } else {
            g_courses.insertTail(code, title, credits);
            ActionRecord rec{"INSERT_COURSE_TAIL", "Inserted " + code + " at TAIL", {}, code, title, credits, {}};
            g_undoStack.push(rec);
        }
        res.status = 201;
        res.set_content(buildCoursesJson(code), "application/json; charset=utf-8");
    });

    svr.Get("/api/undo", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(buildUndoJson(), "application/json; charset=utf-8");
    });

    svr.Post("/api/undo", [](const httplib::Request&, httplib::Response& res) {
        ActionRecord rec;
        if (!g_undoStack.pop(rec)) {
            res.status = 400;
            res.set_content("{\"error\":\"UndoStack underflow: nothing to undo\"}", "application/json; charset=utf-8");
            return;
        }

        if (rec.actionType == "ADD_STUDENT") {
            g_students.removeById(rec.studentData.id);
            saveStudentsToCsv();
        } else if (rec.actionType == "DELETE_STUDENT") {
            g_students.append(rec.studentData);
            saveStudentsToCsv();
        } else if (rec.actionType == "INSERT_COURSE_HEAD" || rec.actionType == "INSERT_COURSE_TAIL") {
            g_courses.deleteByCode(rec.courseCode);
        } else if (rec.actionType == "DELETE_COURSE") {
            g_courses.insertTail(rec.courseCode, rec.courseTitle, rec.courseCredits);
        } else if (rec.actionType == "REVERSE_COURSES") {
            g_courses.reverse();
        } else if (rec.actionType == "ENQUEUE_TICKET") {
            g_serviceQueue.removeRear();
        } else if (rec.actionType == "DEQUEUE_TICKET") {
            g_serviceQueue.prependFront(rec.ticketData);
        }

        std::ostringstream oss;
        oss << "{\"rolledBack\":\"" << jsonEscape(rec.description) << "\""
            << ",\"undo\":" << buildUndoJson() << "}";
        res.set_content(oss.str(), "application/json; charset=utf-8");
    });

    svr.Get("/api/queue", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(buildQueueJson(), "application/json; charset=utf-8");
    });

    svr.Post("/api/queue", [](const httplib::Request& req, httplib::Response& res) {
        std::string action = extractJsonField(req.body, "action");
        if (action == "dequeue") {
            ServiceTicket served;
            if (!g_serviceQueue.dequeue(served)) {
                res.status = 400;
                res.set_content("{\"error\":\"ServiceQueue underflow: queue is empty\"}", "application/json; charset=utf-8");
                return;
            }
            ActionRecord rec{"DEQUEUE_TICKET", "Served ticket #" + std::to_string(served.ticketId), {}, "", "", 0, served};
            g_undoStack.push(rec);
            res.set_content(buildQueueJson(), "application/json; charset=utf-8");
            return;
        }

        std::string studentName = extractJsonField(req.body, "studentName");
        std::string desk = extractJsonField(req.body, "desk");
        if (studentName.empty() || desk.empty()) {
            res.status = 400;
            res.set_content("{\"error\":\"studentName and desk are required\"}", "application/json; charset=utf-8");
            return;
        }

        ServiceTicket ticket{g_nextTicketId++, studentName, desk, "WAITING"};
        if (!g_serviceQueue.enqueue(ticket)) {
            res.status = 400;
            res.set_content("{\"error\":\"ServiceQueue overflow: desk queue is full\"}", "application/json; charset=utf-8");
            return;
        }
        ActionRecord rec{"ENQUEUE_TICKET", "Enqueued ticket #" + std::to_string(ticket.ticketId), {}, "", "", 0, ticket};
        g_undoStack.push(rec);
        res.status = 201;
        res.set_content(buildQueueJson(), "application/json; charset=utf-8");
    });

    svr.Get("/api/run-tests", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(runEmbeddedUnitTestsJson(), "application/json; charset=utf-8");
    });

    svr.Post("/api/run-tests", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(runEmbeddedUnitTestsJson(), "application/json; charset=utf-8");
    });

    svr.Get("/api/export/csv", [](const httplib::Request&, httplib::Response& res) {
        saveStudentsToCsv();
        std::ifstream ifs(CSV_PATH);
        if (!ifs.is_open()) {
            res.status = 404;
            res.set_content("{\"error\":\"CSV file not found\"}", "application/json; charset=utf-8");
            return;
        }
        std::ostringstream oss;
        oss << ifs.rdbuf();
        res.set_header("Content-Disposition", "attachment; filename=\"aut_students.csv\"");
        res.set_content(oss.str(), "text/csv; charset=utf-8");
    });

    std::cout << "AUT Campus Information System listening on http://localhost:8080\n";
    svr.listen("0.0.0.0", 8080);
    return 0;
}
