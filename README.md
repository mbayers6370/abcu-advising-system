# ABCU Advising Assistance Program  
*CS 300 – Data Structures and Algorithms*  
*Matt Bayers*

---

## Overview
This project implements an advising assistance tool for the Computer Science department at ABC University (ABCU).  
The application allows academic advisors to:

1. Load course data from a CSV file  
2. Print a full list of CS courses in alphanumeric order  
3. Look up an individual course and display its title and prerequisites  
4. Generate a valid completion schedule that satisfies all prerequisite constraints (extra credit)

The system is built using C++ and a **hash table** as the primary data structure, based on the analysis completed in Project One.

---

## Features

### Load Course Data
Reads the provided CSV file and stores all course objects in a hash table for fast lookup.

### View All Courses
Prints an alphanumeric course list in ascending order (CSCI100 → CSCI400, etc.).

### View Individual Course
Allows the user to input a course number (for example, `CSCI200`) and displays:
- Course title  
- All prerequisite courses (if any)

### Prerequisite-Aware Completion Schedule (Extra Credit)
Implements a **topological sort** to produce a course completion sequence that satisfies all prerequisite dependencies.  
If a valid ordering is impossible (cycle detected), the program notifies the user.

---

## Data Structure Choice
This program uses a **hash table**, selected because it offers:

- **O(1)** average-case insertion  
- **O(1)** lookup for course retrieval  
- Efficient storage for irregularly indexed course numbers  
- A clean mapping between course IDs and `Course` objects

The hash table was adapted from earlier coursework and expanded to support prerequisite resolution.

---

## File Structure
```text
Project_2.cpp                 # Main program and menu system
CS 300 ABCU_Advising_Program_Input.csv   # Provided course dataset
README.md                     # Project documentation
```

---

## How to Run

### Compile
```bash
g++ -std=c++17 Project_2.cpp -o Project_2
```

### Run
```bash
./Project_2
```

Make sure the CSV file is in the same directory as the executable.

---

## Sample Menu Output
```text
Welcome to the course planner.

1. Load Data Structure.
2. Print Course List.
3. Print Course.
4. Print Completion Schedule.
9. Exit
```

---

## Extra Credit Implementation
The project includes a topological sorting algorithm (Kahn’s Algorithm) to determine an order in which a student can complete all listed courses without breaking prerequisite rules.

This was implemented by:
- Building a directed graph of courses and prerequisites  
- Calculating in-degrees for each node  
- Repeatedly selecting courses with zero unmet prerequisites  
- Detecting cycles (no valid schedule)

---

## Notes
- Course lookup is case-insensitive.  
- Invalid course requests return a clear error message.  
- The program follows SNHU’s coding and menu requirements for Project Two.

---

## Author
**Matt Bayers**

---

## License
This project is for academic use and is part of SNHU’s CS-300 course requirements.
