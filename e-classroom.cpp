#include <iostream>
#include <string>
#include <ctime>
#include <stack>
#include <queue>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <cctype>
using namespace std;
const int MAX_MESSAGE_LENGTH = 259;

struct Student {
    string name;
    int rollNo;
    string userID;
    string password;
    string nickname;
    bool attendance;
};

struct Teacher {
    string name;
    int teacherID;
    string userID;
    string password;
};

struct Assignment {
    string title;
    string description;
    bool submitted;
};

struct Result {
    string assignmentTitle;
    string grade;
};

struct Node {
    string userID;
    Node* next;
};
struct ActivityNode {
    string activity;
    string timestamp;
    ActivityNode* next;
};
struct TNode {
    int id;
    string title;
    int stock;
    vector<TNode*> children;
    TNode(int id, const string& title, int stock = 10) : id(id), title(title), stock(stock) {}
};

queue<int> issueQueue;
stack<int> returnStack;
Node* top = nullptr;
ActivityNode* activityHistory = nullptr;
map<string, set<int>> issuedBooks;
vector<pair<string, string>> messageBoard;
const int MAX_STUDENTS = 100;
Student students[MAX_STUDENTS] = {
    {"Umesh", 197, "Umesh", "UmeshP", "Chinnu"},
    {"Shyanthan", 206, "Shyanthan", "ShyanthanP", "Dimpu"},
    {"Srisanth", 172, "Srisanth", "SrisanthP", "Nana"},
    {"Mukesh", 179, "Mukesh", "MukeshP", "Mukku"},
    {"ShivaSai", 165, "ShivaSai", "ShivaSaiP", "Sai"},
    {"ShivaPrasad", 167, "ShivaPrasad", "ShivaPrasadP", "Shiva"},
    {"Yuvaan", 164, "Yuvaan", "YuvaanP", "Bunny"},
    {"Anwitha", 143, "Anwitha", "AnwithaP", "Chitti"},
    {"Srita", 162, "Srita", "SritaP", "Cutie"},
    {"DurgaBhavani", 1432, "DurgaBhavani", "DurgaBhavaniP"," Sweety"}
};
int numStudents = 10;

Teacher teachers[2] = {
    {"Kiranmaie",1, "Kiranmaie4", "Kiranmaie3"},
    {"Sairam",2, "Sairam4", "Sairam3"}
};

map<string, vector<Assignment>> assignments;
map<string, vector<Result>> results;
map<string, float> cgpas;
string currentUserID;

void processIssueQueue(TNode* root);
void processReturnStack(TNode* root);
void addActivity(string activity);
void displayActivityHistory();
void showMessageBoard();
void postMessage(string userID);
void showAssignments(string userID);
void submitAssignment(string userID, int index);
void viewResults(string userID);
void viewCGPA(string userID);
void viewSubmissionStatusByAssignment();
void markAttendance(string userID);
void viewAttendance();
void studentLogin(string userID, string password, TNode* root);
void teacherLogin(string userID, string password);
void addStudent();
void libraryDashboard(TNode* root);
string getCurrentTimestamp();
void push(string userID);
TNode* findBookNodeByID(TNode* root, int id);
TNode* insertNode(TNode* parent, int id, const string& title, int stock);
void display(TNode* root, int level);
void issueBook(TNode* root, int id);
void returnBook(TNode* root, int id);
int getIntInput(const string& prompt, bool allowBack = true);

void push(string userID) {
    Node* newNode = new Node{userID, top};
    top = newNode;
}
void addActivity(string activity) {
    time_t now = time(0);
    char* dt = ctime(&now);
    ActivityNode* newActivity = new ActivityNode{activity, dt, activityHistory};
    activityHistory = newActivity;
}

void displayActivityHistory() {
    cout << "\n--- Activity History ---\n";
    for (ActivityNode* temp = activityHistory; temp; temp = temp->next)
        cout << temp->activity << " at " << temp->timestamp;
}

void showMessageBoard() {
    cout << "\n--- Message Board ---\n";
    for (size_t i = 0; i < messageBoard.size(); ++i) {
        cout << messageBoard[i].first << " [" << messageBoard[i].second << "]" << endl;
    }
}

void postMessage(string userID) {
    while (true) {
        string msg;
        cout << "Enter your message (or type 'back' to return): ";
        getline(cin, msg);

        if (msg == "back") {
            cout << "Returning to dashboard.\n";
            return;
        }

        if (msg.length() > MAX_MESSAGE_LENGTH) {
            cout << "Message too long. Maximum length is " << MAX_MESSAGE_LENGTH << " characters.\n";
        } else if (!msg.empty()) {
            messageBoard.push_back({userID + ": " + msg, getCurrentTimestamp()});
            addActivity("Posted message: " + msg);
            cout << "Message posted successfully!\n";
            return;
        } else {
            cout << "Message cannot be empty.\n";
        }
    }
}

TNode* findBookNodeByID(TNode* root, int id) {
    if (!root) return nullptr;
    if (root->id == id) return root;
    for (TNode* child : root->children) {
        TNode* result = findBookNodeByID(child, id);
        if (result) return result;
    }
    return nullptr;
}
TNode* insertNode(TNode* parent, int id, const string& title, int stock) {
    TNode* newNode = new TNode(id, title, stock);
    if (parent) parent->children.push_back(newNode);
    return newNode;
}

void display(TNode* root, int level) {
    if (!root) return;
    for (int i = 0; i < level; i++) cout << "  ";
    cout << "- [" << root->id << "] " << root->title << " (Stock: " << root->stock << ")\n";
    for (TNode* child : root->children) display(child, level + 1);
}

void issueBook(TNode* root, int id) {
    TNode* bookNode = findBookNodeByID(root, id);
    if (!bookNode) {
        cout << "Book ID not found.\n";
        return;
    }
    if (bookNode->stock <= 0) {
        cout << "Book '" << bookNode->title << "' is out of stock!\n";
        return;
    }

    issueQueue.push(id);
    issuedBooks[currentUserID].insert(id);
    cout << "Book '" << bookNode->title << "' issue request added to queue.\n";

    processIssueQueue(root);
}

void returnBook(TNode* root, int id) {
    TNode* bookNode = findBookNodeByID(root, id);
    if (!bookNode) {
        cout << "Book ID not found.\n";
        return;
    }

    if (issuedBooks[currentUserID].count(id) == 0) {
        cout << "Return Error: This book was not issued by you.\n";
        return;
    }

    returnStack.push(id);
    cout << "Book '" << bookNode->title << "' return request added to stack.\n";

    processReturnStack(root);
}

int getIntInput(const string& prompt, bool allowBack) {
    int value;
    while (true) {
        cout << prompt << (allowBack ? " (or type 'back' to return): " : ": ");
        string input = "";
        getline(cin, input);

        if (allowBack && input == "back") {
            return -1; // Signal to the calling function that the user wants to go back
        }

        if (all_of(input.begin(), input.end(), ::isdigit)) {
            try {
                value = stoi(input);
                return value;
            } catch (const invalid_argument& e) {
                cout << "Invalid input! Please enter a Number.\n";
            } catch (const out_of_range& e) {
                cout << "Number is too large. Please enter a smaller number.\n";
            }
        } else {
            cout << "Invalid input! Please enter a number.\n";
        }
    }
}

void addStudent() {
    if (numStudents >= MAX_STUDENTS) {
        cout << "Maximum number of students reached.\n";
        return;
    }

    Student newStudent;
    cout << "Enter student name (or type 'back' to return): ";
    getline(cin, newStudent.name);
    if (newStudent.name == "back") return;

    newStudent.rollNo = getIntInput("Enter student roll number", true);
    if (newStudent.rollNo == -1) return;

    cout << "Enter student userID (or type 'back' to return): ";
    getline(cin, newStudent.userID);
    if (newStudent.userID == "back") return;

    cout << "Enter student password (or type 'back' to return): ";
    getline(cin, newStudent.password);
    if (newStudent.password == "back") return;

    cout << "Enter student nickname (or type 'back' to return): ";
    getline(cin, newStudent.nickname);
    if (newStudent.nickname == "back") return;

    bool userIDExists = false;
    for (int i = 0; i < numStudents; ++i) {
        if (students[i].userID == newStudent.userID) {
            userIDExists = true;
            break;
        }
    }

    if (userIDExists) {
        cout << "Error: This userID already exists. Please choose a different userID.\n";
        return;
    }

    students[numStudents] = newStudent;
    numStudents++;

    cout << "Student added successfully!\n";
    addActivity("Added new student: " + newStudent.name);
}

void markAttendance(string userID) {
    for (int i = 0; i < numStudents; i++) {
        if (students[i].userID == userID) {
            students[i].attendance = true;
            addActivity("Marked attendance for student: " + userID);
            cout << "Attendance marked for " << students[i].name << ".\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void viewAttendance() {
    for (int i = 0; i < numStudents; i++) {
        cout << students[i].name << " (" << students[i].userID << "): "
             << (students[i].attendance ? "Present" : "Absent") << endl;
    }
}
void libraryDashboard(TNode* root) {
    while (true) {
        cout << "\n--- Library Dashboard ---\n";
        cout << "1. Display All Books\n2. Find Book by ID\n3. Issue Book\n4. Return Book\n5. Back\n";
        int libChoice;
        string input;
        cout << "Enter your choice: ";
        getline(cin, input);

        if (all_of(input.begin(), input.end(), ::isdigit)) {
            try {
                libChoice = stoi(input);

                int bookID;
                switch (libChoice) {
                    case 1: display(root, 0); break;
                    case 2:
                        bookID = getIntInput("Enter Book ID to search", true);
                        if (bookID == -1) break; // User wants to go back
                        if (TNode* book = findBookNodeByID(root, bookID)) {
                            cout << "Book Found: " << book->title << ", Stock: " << book->stock << "\n";
                        } else {
                            cout << "Book not found.\n";
                        }
                        break;
                    case 3:
                        bookID = getIntInput("Enter Book ID to issue", true);
                        if (bookID == -1) break; // User wants to go back
                        issueBook(root, bookID); break;
                    case 4:
                        bookID = getIntInput("Enter Book ID to return", true);
                        if (bookID == -1) break; // User wants to go back
                        returnBook(root, bookID); break;
                    case 5: return;
                    default: {
                        cout << "Invalid choice!\n";
                    }
                }
            } catch (const invalid_argument& e) {
                cout << "Invalid input! Please enter a number.\n";
            } catch (const out_of_range& e) {
                cout << "Number is too large. Please enter a smaller number.\n";
            }
        } else {
            cout << "Invalid input! Please enter a number.\n";
        }
    }
}
void showAssignments(string userID) {
    cout << "\n--- Assignments ---\n";
    if (assignments.count(userID) && !assignments[userID].empty()) {
        for (size_t i = 0; i < assignments[userID].size(); ++i) {
            const Assignment& a = assignments[userID][i];
            cout << i << ". " << a.title << " | " << a.description
                 << " | Submitted: " << (a.submitted ? "Yes" : "No") << endl;
        }
    } else {
        cout << "No assignments assigned.\n";
    }
}
void submitAssignment(string userID, int index) {
    if (index < 0 || index >= assignments[userID].size()) {
        cout << "Invalid assignment index.\n";
        return;
    }
    assignments[userID][index].submitted = true;
    addActivity("Student " + userID + " submitted assignment '" + assignments[userID][index].title + "'");
    cout << "Assignment submitted!\n";
}
void viewResults(string userID) {
    cout << "\n--- Results ---\n";
    if (results.count(userID)) {
        vector<Result>& userResults = results[userID];
        for (int i = 0; i < (int)userResults.size(); i++) {
            cout << userResults[i].assignmentTitle << ": " << userResults[i].grade << endl;
        }
    } else {
        cout << "No results available.\n";
    }
}

void viewCGPA(string userID) {
    cout << "\n--- CGPA ---\n";
    if (cgpas.count(userID)) {
        cout << "CGPA: " << cgpas[userID] << endl;
    } else {
        cout << "No CGPA available.\n";
    }
}

void viewSubmissionStatusByAssignment() {
    cout << "\nAvailable Assignments:\n";
    set<string> titles;

    for (const auto& pair : assignments) {
        for (const auto& a : pair.second) {
            titles.insert(a.title);
        }
    }

    if (titles.empty()) {
        cout << "No assignments created yet.\n";
        return;
    }

    vector<string> titleList(titles.begin(), titles.end());
    for (int i = 0; i < (int)titleList.size(); ++i) {
        cout << i << ". " << titleList[i] << endl;
    }

    cout << "Select assignment index (or type 'back' to return): ";
    string input;
    getline(cin, input);
    if (input == "back") return;

    int choice;
    while (true) {
        if (!input.empty() && all_of(input.begin(), input.end(), ::isdigit)) {
            choice = stoi(input);
            if (choice >= 0 && choice < (int)titleList.size()) {
                break;
            }
        }
        cout << "Invalid input! Please enter a valid index (0-" << titleList.size() - 1 << "): ";
        getline(cin, input);
        if (input == "back") return;
    }

    string selectedTitle = titleList[choice];
    cout << "\n--- Submission Status for \"" << selectedTitle << "\" ---\n";

    for (const auto& s : students) {
        if (s.userID.empty() || s.name.empty()) continue;

        bool found = false;
        if (assignments.count(s.userID)) {
            for (const auto& a : assignments[s.userID]) {
                if (a.title == selectedTitle) {
                    cout << s.name << " (" << s.userID << "): "
                         << (a.submitted ? "Submitted" : "Not Submitted") << endl;
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            cout << s.name << " (" << s.userID << "): Not Assigned\n";
        }
    }
}
void studentLogin(string userID, string password, TNode* root) {
    for (int i = 0; i < numStudents; i++) {
        if (students[i].userID == userID && students[i].password == password) {
            cout << "Student Login Successful! Welcome, " << students[i].name << " \n";
            push(userID);
            currentUserID = userID;
            markAttendance(userID);

            addActivity("Student " + students[i].name + " logged in successfully");

            while (true) {
                cout << "\n--- Student Dashboard ---\n";
                cout << "1. View Messages\n2. Post Message\n3. View Assignments\n4. Submit Assignment\n5. View Results\n6. View CGPA\n7. View Attendance\n8. Library\n9. Logout\n";
                int choice;
                string input;
                cout << "Enter your choice: ";
                getline(cin, input);
                if (all_of(input.begin(), input.end(), ::isdigit)) {
                    try {
                        choice = stoi(input);
                        switch (choice) {
                            case 1: showMessageBoard(); break;
                            case 2: postMessage(userID); break;
                            case 3: showAssignments(userID); break;
                            case 4: 
                                if (!assignments.count(userID) || assignments[userID].empty()) {
                                    cout << "No assignments have been created yet.\n";
                                } else {
                                    showAssignments(userID);
                                    bool hasPending = false;
                                    for (const auto& a : assignments[userID]) {
                                        if (!a.submitted) {
                                            hasPending = true;
                                            break;
                                        }
                                    }
                                    if (!hasPending) {
                                        cout << "All assignments have already been submitted. No pending submissions.\n";
                                    } else {
                                        cout << "Enter assignment index to submit (or type 'back' to return): ";
                                        string inputIdx;
                                        while (true) {
                                            getline(cin, inputIdx);
                                            if (inputIdx == "back") break;
                                            if (!inputIdx.empty() && all_of(inputIdx.begin(), inputIdx.end(), ::isdigit)) {
                                                int idx = stoi(inputIdx);
                                                if (idx >= 0 && idx < (int)assignments[userID].size()) {
                                                    if (assignments[userID][idx].submitted) {
                                                        cout << "Assignment already submitted! Choose a different assignment.\n";
                                                    } else {
                                                        submitAssignment(userID, idx);
                                                        break;
                                                    }
                                                } else {
                                                    cout << "Invalid index! Please enter a valid index (0-" << assignments[userID].size() - 1 << "): ";
                                                }
                                            } else {
                                                cout << "Invalid index! Please enter a valid index (0-" << assignments[userID].size() - 1 << "): ";
                                            }
                                        }
                                    }
                                }
                                break;

                            case 5: viewResults(userID); break;
                            case 6: viewCGPA(userID); break;
                            case 7: viewAttendance(); break;
                            case 8: libraryDashboard(root); break;
                            case 9: cout << "Logging out... \n"; addActivity("Logged out"); currentUserID = ""; return;
                            default: {
                                cout << "Invalid choice!\n";
                            }
                        }
                    } catch (const invalid_argument& e) {
                        cout << "Invalid input! Please enter a number.\n";
                    } catch (const out_of_range& e) {
                        cout << "Number is too large. Please enter a smaller number.\n";
                    }
                } else {
                    cout << "Invalid input! Please enter a number.\n";
                }
            }
        }
    }

    cout << "Student login failed.\n";
    cout << "Forgot password? (y/n): ";
    string forgotPasswordChoice;
    getline(cin, forgotPasswordChoice);
    if (forgotPasswordChoice == "back") return;

    if (forgotPasswordChoice == "y" || forgotPasswordChoice == "Y") {
        string nickname;
        while (true) {
            cout << "Enter your nickname (or type 'back' to return): ";
            getline(cin, nickname);
            if (nickname == "back") return;

            bool found = false;
            for (int i = 0; i < numStudents; i++) {
                if (students[i].userID == userID && students[i].nickname == nickname) {
                    cout << "Your password is: " << students[i].password << endl;
                    addActivity("Password revealed for userID: " + userID);
                    found = true;
                    break;
                }
            }
            if (found) break;
            else cout << "Nickname incorrect or UserID not found.\n";
        }
    } else {
        addActivity("Failed student login attempt for userID: " + userID);
    }
}

void teacherLogin(string userID, string password) {
    for (int i = 0; i < 2; i++) {
        if (teachers[i].userID == userID && teachers[i].password == password) {
            cout << "Teacher Login Successful! Welcome, " << teachers[i].name << " \n";
            push(userID);
            addActivity("Teacher " + teachers[i].name + " logged in successfully");

            while (true) {
                cout << "\n--- Teacher Dashboard ---\n";
                cout << "1. View Messages\n2. Post Message\n3. View Activity\n4. Create Assignment\n5. Grade Assignment\n6. Enter CGPA\n7. View Submission Status\n8. View Attendance\n9. Logout\n10. Back\n";
                int choice;
                string input;
                cout << "Enter your choice: ";
                getline(cin, input);

                if (input == "back" || input == "10") {
                    cout << "Returning to main menu.\n";
                    return;
                }

                if (all_of(input.begin(), input.end(), ::isdigit)) {
                    try {
                        choice = stoi(input);

                        switch (choice) {
                            case 1: showMessageBoard(); break;
                            case 2: postMessage(teachers[i].userID); break;
                            case 3: displayActivityHistory(); break;
                            case 4: {
                                string title, desc;
                                cout << "Assignment Title (or type 'back' to return): ";
                                getline(cin, title);
                                if (title == "back") break;

                                cout << "Description (or type 'back' to return): ";
                                getline(cin, desc);
                                if (desc == "back") break;

                                for (int j = 0; j < numStudents; j++) {
                                    assignments[students[j].userID].push_back({title, desc, false});
                                }
                                addActivity("Teacher created assignment '" + title + "'");
                                cout << "Assignment created.\n";
                                break;
                            }
                            case 5: {
                                string uid, title, grade;
                                cout << "Student userID (or type 'back' to return): ";
                                getline(cin, uid);
                                if (uid == "back") break;

                                cout << "Assignment title (or type 'back' to return): ";
                                getline(cin, title);
                                if (title == "back") break;

                                bool found = false;
                                if (assignments.count(uid)) {
                                    for (auto& a : assignments[uid]) {
                                        if (a.title == title && a.submitted) {
                                            found = true;
                                            while (true) {
                                                cout << "Enter grade (or type 'back' to return): ";
                                                getline(cin, grade);
                                                if (grade == "back") break;

                                                if (!grade.empty()) {
                                                    results[uid].push_back({title, grade});
                                                    addActivity("Teacher graded assignment '" + title + "' for student " + uid);
                                                    cout << "Grade entered successfully.\n";
                                                    break;
                                                } else {
                                                    cout << "Grade cannot be empty.\n";
                                                }
                                            }
                                            break;
                                        }
                                    }
                                }
                                if (!found) {
                                    cout << "Assignment not submitted or not found.\n";
                                }
                                break;
                            }
                            case 6: {
                                string uid;
                                cout << "Student userID (or type 'back' to return): ";
                                getline(cin, uid);
                                if (uid == "back") break;

                                bool studentFound = false;
                                for (int j = 0; j < numStudents; j++) {
                                    if (students[j].userID == uid) {
                                        studentFound = true;
                                        break;
                                    }
                                }

                                if (!studentFound) {
                                    cout << "Student not found.\n";
                                } else {
                                    while (true) {
                                        cout << "Enter CGPA (or type 'back' to return): ";
                                        string gpa_str;
                                        getline(cin, gpa_str);
                                        if (gpa_str == "back") break;

                                        bool valid = true;
                                        for (char c : gpa_str) {
                                            if (!isdigit(c) && c != '.' && c != '-') {
                                                valid = false;
                                                break;
                                            }
                                        }
                                        if (valid && !gpa_str.empty()) {
                                            try {
                                                float gpa = stof(gpa_str);
                                                cgpas[uid] = gpa;
                                                addActivity("Teacher entered CGPA for " + uid);
                                                cout << "CGPA recorded.\n";
                                                break;
                                            } catch (const invalid_argument& e) {
                                                cout << "Invalid input. Please enter a valid CGPA (e.g., 3.5).\n";
                                            }
                                        } else {
                                            cout << "Invalid input. Please enter a valid CGPA (e.g., 3.5).\n";
                                        }
                                    }
                                }
                                break;
                            }
                            case 7: viewSubmissionStatusByAssignment(); break;
                            case 8: viewAttendance(); break;
                            case 9: cout << "Logging out... \n"; addActivity("Logged out"); return;
                            default: {
                                cout << "Invalid choice!\n";
                            }
                        }
                    } catch (const invalid_argument& e) {
                        cout << "Invalid input! Please enter a number.\n";
                    } catch (const out_of_range& e) {
                        cout << "Number is too large. Please enter a smaller number.\n";
                    }
                } else {
                    cout << "Invalid input! Please enter a number.\n";
                }
            }
        }
    }
    cout << "Teacher login failed.\n";
    addActivity("Failed teacher login attempt for userID: " + userID);
}

void processIssueQueue(TNode* root) {
    if (!issueQueue.empty()) {
        int issueId = issueQueue.front();
        issueQueue.pop();

        TNode* book = findBookNodeByID(root, issueId);
        if (book) {
            cout << "Processed issuing (from queue): '" << book->title << "' [ID: " << issueId << "]\n";
            book->stock--;
        } else {
            cerr << "Error: Book with ID " << issueId << " not found!\n";
        }
    }
}

void processReturnStack(TNode* root) {
    if (!returnStack.empty()) {
        int returnId = returnStack.top();
        returnStack.pop();

        TNode* book = findBookNodeByID(root, returnId);
        if (book) {
            cout << "Processed return (from stack): '" << book->title << "' [ID: " << returnId << "]\n";
            book->stock++;
        } else {
            cerr << "Error: Book with ID " << returnId << " not found!\n";
        }
    }
}

string getCurrentTimestamp() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string ts = dt;
    ts.pop_back();
    return ts;
}

int main() {

    cout << "\n                          Welcome to the E-classroom \n";
    TNode* root = new TNode(0, "Chemistry", 0);
    TNode* organic = insertNode(root, 1, "Organic Chemistry", 5);
    TNode* inorganic = insertNode(root, 2, "Inorganic Chemistry", 3);
    TNode* physical = insertNode(root, 3, "Physical Chemistry", 7);
    insertNode(organic, 4, "Hydrocarbons", 2);
    insertNode(organic, 5, "Aromatic Compounds", 4);
    insertNode(inorganic, 6, "Acids & Bases", 6);
    insertNode(inorganic, 7, "Salts", 1);
    insertNode(physical, 8, "Thermodynamics", 8);
    insertNode(physical, 9, "Kinetics", 5);
    while (true)
    {
        cout << "\n========== Main Menu ==========\n";
        cout << "1. Student Section\n2. Teacher Section\n3. Add Student\n4. Exit\n";
        int mainChoice;
        string input;
        cout << "Enter your choice: ";
        getline(cin, input);
        if (all_of(input.begin(), input.end(), ::isdigit)) {
            try {
                mainChoice = stoi(input);
                switch (mainChoice) {
                    case 1: {
                        while (true) {
                            cout << "\n--- Student Section ---\n";
                            cout << "1. Student Login\n2. Back to Main Menu\n";
                            int studentChoice;
                            string input;
                            cout << "Enter your choice: ";
                            getline(cin, input);
                            if (all_of(input.begin(), input.end(), ::isdigit)) {
                                try {
                                    studentChoice = stoi(input);

                                    if (studentChoice == 2) break;

                                    switch (studentChoice) {
                                        case 1: {
                                            string userID, password;
                                            cout << "Enter userID (or type 'back' to return): ";
                                            getline(cin, userID);
                                            if (userID == "back") break;
                                            cout << "Enter password (or type 'back' to return): ";
                                            getline(cin, password);
                                            if (password == "back") break;
                                            studentLogin(userID, password, root);
                                            break;
                                        }
                                        default: {
                                            cout << "Invalid choice!\n";
                                        }
                                    }
                                } catch (const invalid_argument& e) {
                                    cout << "Invalid input! Please enter a number.\n";
                                } catch (const out_of_range& e) {
                                    cout << "Number is too large. Please enter a smaller number.\n";
                                }
                            } else {
                                cout << "Invalid input! Please enter a number.\n";
                            }
                        }
                        break;
                    }
                    case 2: {
                        while (true) {
                            cout << "\n--- Teacher Section ---\n";
                            cout << "1. Teacher Login\n2. Back to Main Menu\n";
                            int teacherChoice;
                            string input;
                            cout << "Enter your choice: ";
                            getline(cin, input);
                            if (all_of(input.begin(), input.end(), ::isdigit)) {
                                try {
                                    teacherChoice = stoi(input);

                                    if (teacherChoice == 2) break;

                                    switch (teacherChoice) {
                                        case 1: {
                                            string userID, password;
                                            cout << "Enter Teacher userID (or type 'back' to return): ";
                                            getline(cin, userID);
                                            if (userID == "back") break;
                                            cout << "Enter Teacher password (or type 'back' to return): ";
                                            getline(cin, password);
                                            if (password == "back") break;
                                            teacherLogin(userID, password);
                                            break;
                                        }
                                        default: {
                                            cout << "Invalid choice!\n";
                                        }
                                    }
                                } catch (const invalid_argument& e) {
                                    cout << "Invalid input! Please enter a number.\n";
                                } catch (const out_of_range& e) {
                                    cout << "Number is too large. Please enter a smaller number.\n";
                                }
                            } else {
                                cout << "Invalid input! Please enter a number.\n";
                            }
                        }
                        break;
                    }
                    case 3:
                        addStudent();
                        break;
                    case 4:
                        cout << "Exiting program... \n";
                        addActivity("Exited the program");
                        return 0;
                    default: {
                        cout << "Invalid choice! Try again.\n";
                    }
                }
            } catch (const invalid_argument& e) {
                cout << "Invalid input! Please enter a Number.\n";
            } catch (const out_of_range& e) {
                cout << "Number is too large. Please enter a smaller number.\n";
            }
        } else {
            cout << "Invalid input! Please enter a number.\n";
        }
    }
}
