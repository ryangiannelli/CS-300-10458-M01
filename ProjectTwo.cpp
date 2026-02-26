//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Ryan Giannelli
// Version     : 1.0
// Description : ABCU Course Advising Program using Binary Search Tree
//============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

//============================================================================
// Course structure to hold course information
//============================================================================

struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

//============================================================================
// Binary Search Tree Node structure
//============================================================================

struct Node {
    Course course;
    Node* left;
    Node* right;

    // default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // constructor with course
    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

//============================================================================
// Binary Search Tree class
//============================================================================

class BinarySearchTree {

private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();
    void Insert(Course course);
    void PrintAll();
    Course Search(string courseNumber);
    bool IsEmpty();
    void Clear();
};

// constructor
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// destructor
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// recursively delete all nodes
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// check if tree is empty
bool BinarySearchTree::IsEmpty() {
    return root == nullptr;
}

// clear the tree
void BinarySearchTree::Clear() {
    destroyTree(root);
    root = nullptr;
}

// insert a course into the tree
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

// recursive helper to add node in correct position
void BinarySearchTree::addNode(Node* node, Course course) {
    // if new course number is smaller, go left
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    // otherwise go right
    else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
}

// print all courses in order
void BinarySearchTree::PrintAll() {
    inOrder(root);
}

// in-order traversal prints in sorted order
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseName << endl;
        inOrder(node->right);
    }
}

// search for a course by course number
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        // found it
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }
        // go left if smaller
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        // go right if larger
        else {
            current = current->right;
        }
    }

    // not found, return empty course
    Course emptyCourse;
    return emptyCourse;
}

//============================================================================
// Helper functions
//============================================================================

// convert string to uppercase
string toUpperCase(string str) {
    for (size_t i = 0; i < str.length(); i++) {
        str[i] = toupper(str[i]);
    }
    return str;
}

// trim whitespace from string
string trim(string str) {
    // trim leading whitespace
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    // trim trailing whitespace
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// parse a line from the CSV file
vector<string> parseLine(string line) {
    vector<string> tokens;
    stringstream ss(line);
    string token;

    while (getline(ss, token, ',')) {
        tokens.push_back(trim(token));
    }

    return tokens;
}

// load courses from file into BST
bool loadCourses(string filename, BinarySearchTree* bst) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    // clear existing data before loading
    bst->Clear();

    string line;
    int count = 0;

    while (getline(file, line)) {
        // skip empty lines
        if (line.empty()) {
            continue;
        }

        vector<string> tokens = parseLine(line);

        // need at least course number and name
        if (tokens.size() < 2) {
            continue;
        }

        // skip if course number or name is empty
        if (tokens[0].empty() || tokens[1].empty()) {
            continue;
        }

        // create course object
        Course course;
        course.courseNumber = tokens[0];
        course.courseName = tokens[1];

        // add any prerequisites
        for (size_t i = 2; i < tokens.size(); i++) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(tokens[i]);
            }
        }

        // insert into tree
        bst->Insert(course);
        count++;
    }

    file.close();
    cout << count << " courses loaded." << endl;
    return true;
}

// print course information
void printCourseInfo(Course course) {
    cout << course.courseNumber << ", " << course.courseName << endl;

    if (!course.prerequisites.empty()) {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course.prerequisites.size(); i++) {
            cout << course.prerequisites[i];
            if (i < course.prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}



int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    string filename;
    string courseNumber;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        // display menu
        cout << endl;
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << endl;
        cout << "What would you like to do? ";

        // get user input
        cin >> choice;

        // handle invalid input
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {

        case 1:
            // load data structure
            cout << "Enter the file name: ";
            cin >> filename;
            loadCourses(filename, bst);
            break;

        case 2:
            // print course list
            if (bst->IsEmpty()) {
                cout << "No courses loaded. Please load the data structure first." << endl;
            }
            else {
                cout << "Here is a sample schedule:" << endl;
                bst->PrintAll();
            }
            break;

        case 3:
            // print single course
            if (bst->IsEmpty()) {
                cout << "No courses loaded. Please load the data structure first." << endl;
            }
            else {
                cout << "What course do you want to know about? ";
                cin >> courseNumber;
                courseNumber = toUpperCase(courseNumber);
                Course course = bst->Search(courseNumber);
                if (course.courseNumber.empty()) {
                    cout << "Course " << courseNumber << " not found." << endl;
                }
                else {
                    printCourseInfo(course);
                }
            }
            break;

        case 9:
            // exit
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            // invalid option
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    delete bst;
    return 0;
}