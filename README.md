# CS-300-10458-M01
DSA: Analysis and Design

What was the problem you were solving in the projects for this course?:
The goal was to create a course advising program for ABC University that loads course data from a file, prints all courses in alphanumeric order, and allows advisors to look up individual courses with their prerequisites.

How did you approach the problem? Consider why data structures are important to understand.:
I analyzed three data structures (vector, hash table, binary search tree) by writing pseudocode and comparing their runtime complexity. I chose the binary search tree because it provides O(log n) search time and automatically maintains sorted order through in-order traversal. Understanding data structures matters because the right choice significantly impacts performance, especially when files and datasets get larger.

How did you overcome any roadblocks you encountered while going through the activities or project?:
The trickiest part was parsing the CSV file without external libraries. I used stringstream to split lines by commas and created a trim function to handle whitespace. Testing with different inputs helped catch edge cases.

How has your work on this project expanded your approach to designing software and developing programs?:
This project reinforced the value of planning before coding. Writing pseudocode and analyzing runtime first helped me make informed design decisions and avoid rewriting code later.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
I focused on modular code by separating responsibilities into their own functions. Clear variable names and comments make the code easier to understand and modify in the future.
