# Student Record Management System

CodeOrbit Tech — Software Development Internship | Task 3: Version Control Practice Project

A menu-driven C++17 application for managing student records locally. It demonstrates CRUD operations, input validation, file handling, and a Git feature-branch workflow.

## Features
- Add, list, search, update and delete records by unique positive ID.
- Validate marks (0–100), names and menu choices.
- Persist records in `students.txt` between sessions.
- Display grades and class average, pass and fail counts (pass threshold: 50).

## Technologies
C++17, Standard Template Library, file streams, Git and GitHub.

## Setup and usage
Install a C++17-compatible compiler (such as g++) and Git. Open a terminal in the project folder.

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o student_manager.exe
.\student_manager.exe
```

Linux/macOS: `g++ -std=c++17 main.cpp -o student_manager && ./student_manager`

Choose options 1–6 to manage records and view performance; choose 0 to exit. Data is stored locally and is excluded from Git. Use fictional student data for demonstrations.

## Version control
The repository includes initial setup, CRUD implementation, a `feature/performance-summary` branch, a non-fast-forward merge into `main`, and documentation commits. Inspect the history with:

```bash
git log --oneline --graph --all --decorate
git branch
```

## Example verification
Add ID 101 with marks 85, view grade A, restart the application and search for ID 101, update marks to 95, view the summary, then delete the record. The project uses a simplified grading scale for demonstration, not an official institutional policy.

## Repository link
Replace this line with your actual GitHub repository URL after creating the repository.

## Limitations
Local single-user application; no authentication or database server. File storage is plain text and is not intended for confidential student information.
