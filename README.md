# E-Classroom Management System

A console-based **E-Classroom Management System** built in C++ that simulates core academic, administrative, and library workflows for students and teachers. The application demonstrates practical implementations of fundamental data structures—including **n-ary trees, linked lists, stacks, queues, maps, sets, and vectors**—within an interactive CLI environment.

---

## Key Features

### Student Portal
* **Authentication & Recovery:** Secure login via `userID` and `password`, plus nickname-based password recovery.
* **Automated Attendance:** Automatically marks the student as `Present` upon successful login.
* **Assignments & Grades:** View assigned tasks, submit pending assignments with validation, and check graded results and overall CGPA.
* **Discussion Board:** View class announcements and post messages (up to 259 characters) with timestamps.
* **Digital Library:** Browse the hierarchical book catalog, search books by ID, and issue/return books with real-time stock tracking.

### Teacher Portal
* **Assignment Management:** Create and broadcast new assignments to all enrolled students.
* **Grading & Evaluation:** Grade submitted assignments and record student CGPAs with input validation.
* **Progress Monitoring:** Track assignment submission statuses across the entire class and view student attendance records.
* **System Audit Trail:** Inspect chronological activity logs recording logins, submissions, messages, and library transactions.

### Administration
* **Student Registration:** Enroll new students dynamically with duplicate `userID` prevention and capacity checks.

---

## Data Structures & Architecture

| Data Structure | Implementation | Purpose |
| :--- | :--- | :--- |
| **N-ary Tree (`TNode`)** | Custom struct with `vector<TNode*>` | Organizes the Chemistry library catalog hierarchically by category and subtopic, supporting recursive search and traversal. |
| **Queue (`std::queue`)** | `issueQueue` | Processes book borrowing requests in FIFO order and decrements available stock. |
| **Stack (`std::stack`)** | `returnStack` | Handles book return requests in LIFO order and restores stock counts. |
| **Singly Linked List** | `ActivityNode` & `Node` | Maintains a reverse-chronological activity log (`activityHistory`) and tracks session login history (`top`). |
| **Associative Maps & Sets** | `std::map`, `std::set` | Maps student `userID`s to assignments, grades, CGPAs, and sets of currently issued book IDs (`issuedBooks`). |
| **Vectors & Arrays** | `std::vector`, `Student[]` | Stores dynamic message board entries and manages fixed-capacity student/teacher rosters. |

---

## Getting Started

### Prerequisites
* A C++ compiler supporting **C++11 or later** (e.g., `g++`, `clang++`, or MSVC).

### Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/umesh-197/E-Classroom.git](https://github.com/umesh-197/E-Classroom.git)
   cd E-Classroom
   ```

2. **Compile the source code:**
   ```bash
   g++ -std=c++11 -Wall -O2 e-classroom.cpp -o e-classroom
   ```

3. **Run the application:**
   * **Linux / macOS:**
     ```bash
     ./e-classroom
     ```
   * **Windows:**
     ```cmd
     e-classroom.exe
     ```

---

## Default Credentials

Use the pre-configured accounts below to test the application immediately:

*(Additional student records are initialized in the `students` array inside `e-classroom.cpp`.)*

---

## Library Catalog Hierarchy

The pre-loaded Chemistry library tree is structured as follows:

* **[0] Chemistry**
  * **[1] Organic Chemistry** (Stock: 5)
    * **[4] Hydrocarbons** (Stock: 2)
    * **[5] Aromatic Compounds** (Stock: 4)
  * **[2] Inorganic Chemistry** (Stock: 3)
    * **[6] Acids & Bases** (Stock: 6)
    * **[7] Salts** (Stock: 1)
  * **[3] Physical Chemistry** (Stock: 7)
    * **[8] Thermodynamics** (Stock: 8)
    * **[9] Kinetics** (Stock: 5)

---

## Future Improvements

* **Persistent Storage:** Integrate file I/O (CSV/JSON) or SQLite so student records, assignments, grades, and book stock persist across sessions.
* **Memory Management:** Add a destructor/cleanup routine to free dynamically allocated `TNode`, `Node`, and `ActivityNode` pointers upon exit.
* **Security Enhancements:** Replace plaintext password storage with salted hashes and mask terminal password input.
