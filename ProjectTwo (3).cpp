// Name: Kamaljit Rooprai
// Project2: Week 7
// Date: 12.09.2026


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// The title and the prerequisite numbers, a course object carries the number
struct Course {
	string courseNumber;
	string courseName;
	vector<string> prerequisites;
};
struct Node {
	Course course;
	Node* left;
	Node* right;
};

// HELPER FUNCTIONS //
Node* insertCourse(Node* root, const Course& course) {
	if (root == nullptr) {
		return new Node{ course, nullptr, nullptr };
	}

	if (course.courseNumber < root->course.courseNumber) {
		root->left = insertCourse(root->left, course);
	}
	else if (course.courseNumber > root->course.courseNumber) {
		root->right = insertCourse(root->right, course);
	}

	return root;
}


// Remove spaces, tabs and \r from both sides of a string
string trim(const string& text) {
	size_t start = text.find_first_not_of(" \t\r\n");
	if (start == string::npos) {
		return "";
	}
	size_t end = text.find_last_not_of(" \t\r\n");
	return text.substr(start, end - start + 1);
}


// All upper case string
string toUpper(string text) {
	for (size_t i = 0; i < text.size(); i++) {
		text[i] = toupper(static_cast<unsigned char>(text[i]));
	}
	return text;
}


//Sorting used on coparing two courses
bool compareCourses(const Course& a, const Course& b) {
	return a.courseNumber < b.courseNumber;
}


// Lookout for a course with its own number. Returns a pointer, or nullptr (if not found).
const Course* findCourse(const Node* root, const string& number) {
	if (root == nullptr) {
		return nullptr;
	}

	if (number == root->course.courseNumber) {
		return &(root->course);
	}

	if (number < root->course.courseNumber) {
		return findCourse(root->left, number);
	}

	return findCourse(root->right, number);
}


// LOADING FILE  //


// File reads into the vector. Returns true if it worked.
void deleteTree(Node* root) {
	if (root == nullptr) {
		return;
	}

	deleteTree(root->left);
	deleteTree(root->right);
	delete root;
}
bool loadCourses(const string& fileName, Node*& courses) {
	ifstream file(fileName);
	if (!file.is_open()) {
		cout << "Error: unable to open the file \"" << fileName << "\"." << endl;
		return false;
	}

	vector<Course> loaded;
	// load into a temp vector therefore bad files do not break the previous old data
	string line;
	int lineNumber = 0;


	while (getline(file, line)) {
		lineNumber++;
		line = trim(line);
		if (line.empty()) {
			continue;
		}

		// line split by commas
		vector<string> parts;
		stringstream ss(line);
		string piece;
		while (getline(ss, piece, ',')) {
			parts.push_back(trim(piece));
		}


		// each line needs at least a course # and a name
		if (parts.size() < 2 || parts[0].empty() || parts[1].empty()) {
			cout << "Error: line " << lineNumber
				<< " is missing a course number or name. File is not loaded." << endl;
			return false;
		}


		Course course;
		course.courseNumber = toUpper(parts[0]);
		course.courseName = parts[1];

		// everything after the name is a prerequisite
		for (size_t i = 2; i < parts.size(); i++) {
			if (!parts[i].empty()) {
				course.prerequisites.push_back(toUpper(parts[i]));
			}
		}
		loaded.push_back(course);
	}
	file.close();

	Node* newRoot = nullptr;

	for (size_t i = 0; i < loaded.size(); i++) {
		newRoot = insertCourse(newRoot, loaded[i]);
	}

	// second pass: make sure every prerequisite is also a course in the file
	for (size_t i = 0; i < loaded.size(); i++) {
		for (size_t j = 0; j < loaded[i].prerequisites.size(); j++) {
			if (findCourse(newRoot, loaded[i].prerequisites[j]) == nullptr) {
				cout << "Error: prerequisite " << loaded[i].prerequisites[j]
					<< " for " << loaded[i].courseNumber
					<< " is not a course in the file. File not loaded." << endl;
				deleteTree(newRoot);
				return false;
			}
		}
	}

	deleteTree(courses);
	courses = newRoot;
	return true;
}


// PRINTING  //

// Courses sorting and printing in alphanumeric order
void printCourseList(const Node* courses) {
	if (courses == nullptr) {
		return;
	}

	printCourseList(courses->left);

	cout << courses->course.courseNumber << ", "
		<< courses->course.courseName << endl;

	printCourseList(courses->right);
}


// Print one course with its prerequisites
void printCourse(const Node* courses, const string& number) {
	const Course* course = findCourse(courses, number);
	if (course == nullptr) {
		cout << number << " not found." << endl;
		return;
	}

	cout << course->courseNumber << ", " << course->courseName << endl;


	if (course->prerequisites.empty()) {
		cout << "Prerequisites: None" << endl;
		return;
	}


	cout << "Prerequisites: ";
	for (size_t i = 0; i < course->prerequisites.size(); i++) {
		if (i > 0) {
			cout << ",";
		}
		cout << course->prerequisites[i];
	}
	cout << endl;


	// show title on each prerequisite
	for (size_t i = 0; i < course->prerequisites.size(); i++) {
		const Course* prereq = findCourse(courses, course->prerequisites[i]);
		if (prereq != nullptr) {
			cout << " " << prereq->courseNumber << ", " << prereq->courseName << endl;
		}
	}
}


void printMenu() {
	cout << endl;
	cout << "   1. Load Data Structure." << endl;
	cout << "   2. Print Course List." << endl;
	cout << "   3. Print Course." << endl;
	cout << "   9. Exit" << endl;
	cout << endl;

}


// MAIN //

int main() {
	Node* courses = nullptr;
	bool dataLoaded = false;
	string choiceText;


	cout << "Welcome to course planner." << endl;

	while (true) {
		printMenu();
		cout << "What would you want to do? ";
		getline(cin, choiceText);
		choiceText = trim(choiceText);


		if (!cin) {
			break;
		}

		if (choiceText == "1") {
			string fileName;
			cout << "Enter the name of file: ";
			getline(cin, fileName);
			fileName = trim(fileName);


			if (loadCourses(fileName, courses)) {
				dataLoaded = true;
				cout << "Data loaded successfully." << endl;
			}
		}

		else if (choiceText == "2") {
			if (!dataLoaded) {
				cout << "Load the data first (option 1)." << endl;
			}
			else {
				printCourseList(courses);
			}
		}

		else if (choiceText == "3") {
			if (!dataLoaded) {
				cout << "Load data first (option 1)." << endl;

			}
			else {
				string number;
				cout << "What course do you want me to know about? ";
				getline(cin, number);
				number = toUpper(trim(number));
				printCourse(courses, number);
			}
		}
		else if (choiceText == "9") {
			cout << "Thank you for using this course planner!" << endl;
			break;
		}
		else {
			cout << choiceText << " is not a valid option." << endl;
		}
	}
	deleteTree(courses);
	return 0;
}
