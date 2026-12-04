# AUT Campus Information System & Data Structures Visualizer

**Target Institution:** Aqaba University of Technology (AUT) — Faculty of Information Technology  
**Stack:** C++17 Local HTTP REST Server + Vanilla HTML5 / CSS3 / ES6+ JavaScript  
**Constraints:** Zero external AI/cloud APIs, zero Python, zero C++ STL containers (`std::vector`, `std::list`, `std::map`, etc.).

---

## Folder Structure

```text
aut-campus-ds/
├── PROJECT_RULES.md
├── README.md
├── backend/
│   ├── include/
│   │   ├── Student.h
│   │   ├── DynamicArray.h
│   │   ├── LinkedList.h
│   │   ├── UndoStack.h
│   │   ├── ServiceQueue.h
│   │   └── httplib.h
│   ├── src/
│   │   └── main.cpp
│   └── tests/
│       └── unit_tests.cpp
├── data/
│   └── aut_students.csv
└── frontend/
    ├── index.html
    ├── css/
    │   └── style.css
    └── js/
        ├── canvas-bg.js
        └── app.js
```

---

## Build & Run Instructions (Local / Offline)

Run all commands from the `aut-campus-ds/` root directory so relative paths to `data/aut_students.csv` and `frontend/` resolve correctly.

### Windows (MinGW-w64 / MSYS2 g++)

```powershell
# Compile and run unit tests
g++ -std=c++17 -Wall -Wextra -Ibackend/include backend/tests/unit_tests.cpp -o unit_tests.exe
.\unit_tests.exe

# Compile and start the local REST API + web server
g++ -std=c++17 -Wall -Wextra -Ibackend/include backend/src/main.cpp -lws2_32 -o aut_server.exe
.\aut_server.exe
```

### Windows (MSVC Developer Command Prompt)

```bat
cl /std:c++17 /EHsc /Ibackend\include backend\tests\unit_tests.cpp /Fe:unit_tests.exe
unit_tests.exe

cl /std:c++17 /EHsc /Ibackend\include backend\src\main.cpp ws2_32.lib /Fe:aut_server.exe
aut_server.exe
```

### Linux / macOS (g++ or clang++)

```bash
# Compile and run unit tests
g++ -std=c++17 -Wall -Wextra -Ibackend/include backend/tests/unit_tests.cpp -o unit_tests
./unit_tests

# Compile and start the local REST API + web server
g++ -std=c++17 -Wall -Wextra -Ibackend/include backend/src/main.cpp -pthread -o aut_server
./aut_server
```

Once running, open your browser to:
`http://localhost:8080`

---

## REST API Endpoints

| Method | Endpoint | Description |
|--------|----------|-------------|
| `GET` | `/api/students` | List all students + DynamicArray capacity/size telemetry |
| `POST` | `/api/students` | Add a student (`id`, `name`, `major`, `gpa`) and push Undo record |
| `GET` | `/api/courses` | List sequential course plan nodes from `SinglyLinkedList` |
| `POST` | `/api/courses` | Perform `insert_head`, `insert_tail`, `delete`, `search`, or `reverse` |
| `GET` | `/api/undo` | Inspect `UndoStack` state |
| `POST` | `/api/undo` | Pop top `ActionRecord` and roll back the last student/course/queue action |
| `GET` | `/api/queue` | List `ServiceQueue` tickets (`front`, `rear`, `size`, `capacity`) |
| `POST` | `/api/queue` | `enqueue` a new campus service ticket or `dequeue` the front ticket |
| `GET` / `POST` | `/api/run-tests` | Execute embedded C++ boundary & structure test suite and return JSON |
| `GET` | `/api/export/csv` | Download `data/aut_students.csv` |
