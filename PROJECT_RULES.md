# PROJECT_RULES.md — AUT Campus Information System & DS Visualizer

> **AGENT INSTRUCTION (ANTIGRAVITY IDE):**
> Read this file before generating, refactoring, or debugging any code. Update the `[PROGRESS_TRACKER]` and `[CV_ACHIEVEMENTS_LOG]` sections automatically whenever a milestone or module is completed. Never violate the strict constraints below.

---

## 1. PROJECT IDENTITY & DOMAIN
- **Project Name:** AUT Campus Information System & Interactive Data Structures Platform
- **Target Institution:** Aqaba University of Technology (AUT — جامعة العقبة للتكنولوجيا)
- **Domain Context:** Student record management, sequential course planning, campus service queues (Admissions, Finance, Student Affairs), and operation rollback (Undo) tailored for AUT Faculty of Information Technology.
- **Dual Academic Purpose:**
  1. **Data Structures Course:** 8-week incremental project (currently executing **Week 1: Design & ADT** and **Week 2: Linear Data Structures**).
  2. **Web Applications Course:** Local Full-Stack Client-Server web portal compliant with WCAG 2.1 AA and Jordanian E-Gov UI/UX standards.

---

## 2. STRICT ARCHITECTURAL GUARDRAILS (NON-NEGOTIABLE)
1. **ZERO External AI / Cloud APIs:**
   - Strictly forbidden: Gemini, OpenAI, ChatGPT, Claude, LLMs, MCP servers, or any external cloud APIs. The application must run 100% locally/offline.
2. **NO Python:**
   - Do NOT generate `.py` scripts, Flask, or FastAPI servers.
3. **Backend Stack:**
   - **C++17** local HTTP REST API server (`backend/src/main.cpp` using single-header `httplib.h`) directly powered by custom C++ data structures and persisted via local CSV files (`data/aut_students.csv`).
4. **ZERO Built-in Data Structure Containers (From-Scratch Rule):**
   - Strictly **BANNED** in `backend/`: `std::vector`, `std::list`, `std::forward_list`, `std::stack`, `std::queue`, `std::deque`, `std::map`, `std::unordered_map`, `std::set`, and `<algorithm>`.
   - All 4 linear structures (`DynamicArray`, `SinglyLinkedList`, `UndoStack`, `ServiceQueue`) MUST be implemented manually using raw pointers (`new` / `delete`), manual capacity doubling (`capacity * 2`), `head`/`tail` pointers, `top` index, and `front`/`rear` pointers.
5. **Frontend Stack & Visual Identity:**
   - **HTML5, CSS3, Vanilla JavaScript (ES6+)** communicating with the C++ backend via `fetch('/api/...')`. Lightweight frontend animation/icon helpers are permitted, but core API logic must stay clean and modular.
   - **AUT Color Palette (Eye-Friendly Dark Slate & Coastal Blue):**
     - Primary Blue: `#005A9C` / `#0096C7`
     - Accent Yellow/Gold: `#F4B400` / `#E09F3E`
     - Neutral Slate Gray: `#1E293B` (cards), `#334155` (borders), `#94A3B8` (muted text)
     - Deep Background Canvas: `#0B1320` (no harsh pure `#FFFFFF` backgrounds)
   - **Zero Emojis:** Never output Unicode emojis in code, UI labels, buttons, or console logs. Use geometric SVG icons and clean typography.
   - **Interactive Elements:** Maintain the draggable HTML5 Canvas data-cubes background (`canvas-bg.js`) and the Linked-List visual navigation bar (`[HEAD] -> ... -> [NULL]`).

---

## 3. FOLDER & MODULE ARCHITECTURE
```text
aut-campus-ds/
├── PROJECT_RULES.md          # Master governance, progress tracker & CV log (this file)
├── README.md                 # Local build & run commands
├── backend/
│   ├── include/
│   │   ├── Student.h         # Data models (Student, CourseNode, ActionRecord, ServiceTicket)
│   │   ├── DynamicArray.h    # Manual dynamic array with 2x resize & O(1) amortized append
│   │   ├── LinkedList.h      # Manual singly linked list with insert, delete, search, reverse
│   │   ├── UndoStack.h       # Manual LIFO stack for operation rollback
│   │   ├── ServiceQueue.h    # Manual FIFO queue for campus service desks
│   │   └── httplib.h         # Single-header C++ HTTP server
│   ├── src/
│   │   └── main.cpp          # Local REST API endpoints + CSV file I/O + static frontend host
│   └── tests/
│       └── unit_tests.cpp    # Automated unit tests (Empty, Full/Resize, Overflow, Underflow)
├── data/
│   └── aut_students.csv      # Persistent structured storage
└── frontend/
    ├── index.html            # Semantic HTML5, WCAG AA, AR/EN toggle, font resizer
    ├── css/
    │   └── style.css         # AUT Blue/Yellow/Slate theme + Linked-List navbar
    └── js/
        ├── canvas-bg.js      # Draggable interactive data cubes & pointer lines
        └── app.js            # REST API integration, live memory visualizer & test runner
```

---

## 4. PROGRESS TRACKER
- [x] **Week 1 — Design & ADT Specification:**
  - [x] ADT definitions (Operations, Preconditions, Time Complexity) rendered in UI & docs
  - [x] Module Diagram & CSV persistence schema (`data/aut_students.csv`)
- [x] **Week 2 — Core Linear Data Structures (C++ Manual Implementation):**
  - [x] `DynamicArray.h` (initial capacity 2, manual 2x reallocation, ID search)
  - [x] `LinkedList.h` (head/tail insert, delete by code, search, in-place `reverse()`)
  - [x] `UndoStack.h` (LIFO push/pop/peek for state rollback)
  - [x] `ServiceQueue.h` (FIFO enqueue/dequeue/front for AUT student services)
  - [x] `unit_tests.cpp` (100% pass rate on empty, full, and edge cases)
- [x] **Full-Stack Integration:**
  - [x] `main.cpp` REST APIs (`GET/POST /api/students`, `/api/courses`, `/api/undo`, `/api/queue`, `/api/run-tests`, `/api/export/csv`)
  - [x] Interactive Frontend Visualizers + Draggable Canvas Cubes
- [ ] **Future Extensibility (Weeks 3–8 Ready):**
  - [ ] Reserved hooks for Trees (BST/AVL for GPA ranking), Hash Tables ($O(1)$ student lookup), and Graphs (AUT campus navigation / course prerequisites).

---

## 5. CV & PORTFOLIO ACHIEVEMENTS LOG (AUTO-MAINTAINED FOR RESUME)
> **AGENT RULE:** Whenever you finish implementing or optimizing a module, append a concise, ATS-friendly, impact-driven bullet point below so the developer can directly copy it into their Harvard-style Software Engineering CV.

- **Architecture & Systems Engineering:** Architected and built a full-stack Campus Information System and interactive Data Structures visualizer for Aqaba University of Technology (AUT) using a custom C++17 HTTP REST backend and a Vanilla HTML5/CSS3/JS frontend with zero external libraries.
- **Algorithmic Implementation:** Engineered core linear data structures (`DynamicArray`, `SinglyLinkedList`, `UndoStack`, `ServiceQueue`) from scratch in C++ using manual memory management and pointer manipulation, achieving $O(1)$ amortized insertion, $O(n)$ in-place pointer reversal, and deterministic LIFO state rollback.
- **Quality Assurance & Accessibility:** Developed an automated C++ unit testing suite validating boundary conditions (overflow, underflow, dynamic reallocation) exposed via REST APIs to a WCAG 2.1 AA-compliant bilingual (AR/EN) dashboard.
- **Zero-Dependency HTTP & Persistence Layer:** Built a cross-platform C++17 socket-based HTTP/1.1 server (`httplib.h`) and CSV persistence engine (`aut_students.csv`) with zero STL containers, serving live memory visualizations and interactive draggable Canvas nodes.
