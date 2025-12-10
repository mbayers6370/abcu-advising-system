#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <cctype>
#include <unordered_map>
#include <queue>

using namespace std;

// -----------------------------
// Data model
// -----------------------------

struct Course {
    string courseNumber;                // e.g., CSCI300
    string courseName;                  // e.g., Introduction to Algorithms
    vector<string> prerequisites;       // list of course numbers
};

// -----------------------------
// Hash table implementation
// -----------------------------

struct HashNode {
    Course course;
    HashNode* next;

    HashNode(const Course& c) : course(c), next(nullptr) {}
};

class HashTable {
public:
    explicit HashTable(unsigned int size = 179);
    ~HashTable();

    void Insert(const Course& course);
    Course* Search(const string& courseNumber);
    vector<Course> GetAllCourses() const;
    void Clear();

private:
    vector<HashNode*> buckets;
    unsigned int tableSize;

    unsigned int Hash(const string& key) const;
};

HashTable::HashTable(unsigned int size) : tableSize(size) {
    buckets.assign(tableSize, nullptr);
}

HashTable::~HashTable() {
    Clear();
}

void HashTable::Clear() {
    // delete all nodes in every bucket
    for (unsigned int i = 0; i < tableSize; ++i) {
        HashNode* node = buckets[i];
        while (node != nullptr) {
            HashNode* temp = node;
            node = node->next;
            delete temp;
        }
        buckets[i] = nullptr;
    }
}

unsigned int HashTable::Hash(const string& key) const {
    unsigned int hash = 0;
    for (char ch : key) {
        hash = hash * 31 + static_cast<unsigned char>(ch);
    }
    return hash % tableSize;
}

void HashTable::Insert(const Course& course) {
    unsigned int index = Hash(course.courseNumber);

    HashNode* node = buckets[index];

    if (node == nullptr) {
        buckets[index] = new HashNode(course);
        return;
    }

    // traverse chain: update if exists, otherwise append
    HashNode* prev = nullptr;
    while (node != nullptr) {
        if (node->course.courseNumber == course.courseNumber) {
            node->course = course;     // replace existing
            return;
        }
        prev = node;
        node = node->next;
    }

    // append new node at end
    prev->next = new HashNode(course);
}

Course* HashTable::Search(const string& courseNumber) {
    unsigned int index = Hash(courseNumber);
    HashNode* node = buckets[index];

    while (node != nullptr) {
        if (node->course.courseNumber == courseNumber) {
            return &(node->course);
        }
        node = node->next;
    }

    return nullptr; // not found
}

vector<Course> HashTable::GetAllCourses() const {
    vector<Course> all;

    for (unsigned int i = 0; i < tableSize; ++i) {
        HashNode* node = buckets[i];
        while (node != nullptr) {
            all.push_back(node->course);
            node = node->next;
        }
    }

    return all;
}

// -----------------------------
// Helper functions
// -----------------------------

// trim whitespace from both ends of a string
string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// convert string to upper case (used for course numbers)
string ToUpper(const string& s) {
    string result = s;
    for (char& ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

// load course data from CSV file into the hash table
bool LoadData(const string& fileName, HashTable& table) {
    ifstream inFile(fileName);
    if (!inFile.is_open()) {
        return false;
    }

    table.Clear();

    string line;
    while (getline(inFile, line)) {
        line = Trim(line);
        if (line.empty()) {
            continue; // skip blank lines
        }

        stringstream ss(line);
        string number;
        string name;

        // course number
        if (!getline(ss, number, ',')) {
            continue;
        }
        number = ToUpper(Trim(number));

        // course name
        if (!getline(ss, name, ',')) {
            continue;
        }
        name = Trim(name);

        // remaining tokens are prerequisites (if any)
        vector<string> prereqs;
        string token;
        while (getline(ss, token, ',')) {
            token = Trim(token);
            if (!token.empty()) {
                prereqs.push_back(ToUpper(token));
            }
        }

        Course c;
        c.courseNumber = number;
        c.courseName = name;
        c.prerequisites = prereqs;

        table.Insert(c);
    }

    return true;
}

// print all courses in alphanumeric order
void PrintCourseList(HashTable& table) {
    vector<Course> courses = table.GetAllCourses();

    sort(courses.begin(), courses.end(), [](const Course& a, const Course& b) {
        return a.courseNumber < b.courseNumber;
    });

    cout << "Here is a sample schedule:" << endl << endl;

    for (const Course& c : courses) {
        cout << c.courseNumber << ", " << c.courseName << endl;
    }

    cout << endl;
}

// print detailed information for a single course
void PrintCourse(HashTable& table) {
    cout << "What course do you want to know about? ";
    string input;
    getline(cin, input);

    string courseNumber = ToUpper(Trim(input));

    Course* course = table.Search(courseNumber);
    if (course == nullptr) {
        cout << "Course " << courseNumber << " not found." << endl << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->courseName << endl;
    cout << "Prerequisites: ";

    if (course->prerequisites.empty()) {
        cout << "None";
    } else {
        for (size_t i = 0; i < course->prerequisites.size(); ++i) {
            cout << course->prerequisites[i];
            if (i + 1 < course->prerequisites.size()) {
                cout << ", ";
            }
        }
    }

    cout << endl << endl;
}

// compute a course schedule that respects prerequisite constraints
// returns an empty vector and sets possible = false if no valid order exists
vector<Course> ComputeCompletionSchedule(HashTable& table, bool& possible) {
    vector<Course> allCourses = table.GetAllCourses();
    vector<Course> schedule;
    possible = true;

    if (allCourses.empty()) {
        return schedule;
    }

    // map courseNumber -> Course for lookup
    unordered_map<string, Course> courseMap;
    for (const Course& c : allCourses) {
        courseMap[c.courseNumber] = c;
    }

    // build in-degree map and adjacency list (prereq -> list of dependents)
    unordered_map<string, int> indegree;
    unordered_map<string, vector<string>> adj;

    for (const Course& c : allCourses) {
        indegree[c.courseNumber] = 0;
    }

    for (const Course& c : allCourses) {
        for (const string& prereq : c.prerequisites) {
            // if a prerequisite is not present as a course, schedule is invalid
            if (courseMap.find(prereq) == courseMap.end()) {
                possible = false;
                return {};
            }
            adj[prereq].push_back(c.courseNumber);
            indegree[c.courseNumber] += 1;
        }
    }

    // queue for all courses with no remaining prerequisites
    queue<string> q;
    for (auto& entry : indegree) {
        if (entry.second == 0) {
            q.push(entry.first);
        }
    }

    // Kahn's algorithm for topological sort
    while (!q.empty()) {
        string courseNum = q.front();
        q.pop();

        schedule.push_back(courseMap[courseNum]);

        auto it = adj.find(courseNum);
        if (it != adj.end()) {
            for (const string& dep : it->second) {
                indegree[dep] -= 1;
                if (indegree[dep] == 0) {
                    q.push(dep);
                }
            }
        }
    }

    // if not all courses included in the schedule, there is a cycle
    if (schedule.size() != indegree.size()) {
        possible = false;
        return {};
    }

    return schedule;
}

// print a completion schedule that obeys prerequisite constraints
void PrintCompletionSchedule(HashTable& table) {
    bool possible = true;
    vector<Course> schedule = ComputeCompletionSchedule(table, possible);

    if (!possible) {
        cout << "No valid schedule can be generated due to prerequisite constraints." << endl << endl;
        return;
    }

    if (schedule.empty()) {
        cout << "No courses are available to schedule." << endl << endl;
        return;
    }

    cout << "Here is a course schedule that satisfies all prerequisite requirements:" << endl << endl;
    for (const Course& c : schedule) {
        cout << c.courseNumber << ", " << c.courseName << endl;
    }
    cout << endl;
}

// -----------------------------
// Main program (menu loop)
// -----------------------------

int main() {
    HashTable courses;          // hash table storing Course objects
    bool dataLoaded = false;

    cout << "Welcome to the course planner." << endl << endl;

    while (true) {
        cout << "  1. Load Data Structure." << endl;
        cout << "  2. Print Course List." << endl;
        cout << "  3. Print Course." << endl;
        cout << "  4. Print Completion Schedule." << endl;
        cout << "  9. Exit" << endl << endl;

        cout << "What would you like to do? ";
        string input;
        getline(cin, input);
        input = Trim(input);

        if (input.empty()) {
            cout << "Input is not a valid option." << endl << endl;
            continue;
        }

        int choice = 0;
        try {
            choice = stoi(input);
        } catch (...) {
            cout << input << " is not a valid option." << endl << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            cout << "Enter the file name: ";
            string fileName;
            getline(cin, fileName);
            fileName = Trim(fileName);

            if (fileName.empty()) {
                cout << "No file name entered." << endl << endl;
                break;
            }

            if (LoadData(fileName, courses)) {
                dataLoaded = true;
                cout << "Data loaded successfully." << endl << endl;
            } else {
                cout << "Error: could not open file '" << fileName << "'." << endl << endl;
            }
            break;
        }
        case 2:
            if (!dataLoaded) {
                cout << "Data structure has not been loaded yet." << endl << endl;
            } else {
                PrintCourseList(courses);
            }
            break;

        case 3:
            if (!dataLoaded) {
                cout << "Data structure has not been loaded yet." << endl << endl;
            } else {
                PrintCourse(courses);
            }
            break;

        case 4:
            if (!dataLoaded) {
                cout << "Data structure has not been loaded yet." << endl << endl;
            } else {
                PrintCompletionSchedule(courses);
            }
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            return 0;

        default:
            cout << choice << " is not a valid option." << endl << endl;
            break;
        }
    }
}
