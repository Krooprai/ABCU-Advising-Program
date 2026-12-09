# ABCU-Advising-Program
# CS 300 b Journal   
ABCU Advising Assistance Program

Student: Kamaljit Rooprai

This repository has two pieces of my work from CS 300:

Project One: my pseudocode and run-time/memory analysis for a vector, a hash table, and a binary search tree.
Project Two: ProjectTwo.cpp, a C++ program that loads the course file, prints the courses in alphanumeric order, and shows the title and prerequisites of one course.



## Technical skills shown

Data structures: Vector, hash table, and binary search tree;  Algorithms: Merge sort, std::sort, linear search, in order traversal; Runtime analysis: BigO for load, find, and print like vector find is O(n), tree find O(log n) on average, and printing a tree in order is O(n); C++: Structs, vectors, file input with ifstream, string handling, pointers, and functions; Problem solving: Planning with pseudocode first, then input checking, and testing with good and bad input.


## Reflection

What was the problem you were solving in this class?
The ABCU advisors needed a regular but simple program that reads their course file and lets them print a sorted list of all the Computer Science courses. They also needed to look up one course and see its title and prerequisites.

How did you approach the problem and why data structures are crucial?
First, I compared 3 data structures in Project One: a vector, a hash table, and a binary search tree. Then, I wrote pseudocode for each one and looked at the run time and memory. This helped me see why data structures matter, because the same task can be slow or fast depending on what you pick. 

Second, for Project 2 I read the file into course objects, then sorted/printed them. I kept the code simple, so I used a vector and sorted a copy of it before printing. For this small file (8 courses) that works fine. If the course list was much bigger, I would use the binary search tree I recommended in Project One, since it prints in order and finds a course faster.

How did you overcome roadblocks?
The first problem was the CSV file. It had extra commas at the end of some lines and hidden Windows line endings, so my first version read empty prerequisites. I fixed it by trimming each piece of text and skipping empty ones. Another problem was making sure a prerequisite really exists in the file, so I added a second pass that checks this. I also tested bad input like a wrong menu number, a course that doesn't exist as well as a file name that is not right.

How has this project expanded your approach to designing software/programs?
Before, I would just start coding. But now, I plan first with pseudocode and think about the run time and memory before I pick a data structure. So, writing the pseudocode first made the C++ much easier because I already knew the steps.

How has this project evolved the way you write maintainable, readable, and adaptable programs?
Well, I split the program into small functions (load, sort, print, find) so each one does one job. I used clear names and comments, and I added error messages for bad input. It is easier to read now, and if I want to change the data structure later, then I only need to change a few functions instead of the whole program.
