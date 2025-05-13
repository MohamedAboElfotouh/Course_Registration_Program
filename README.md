Overview
This project is a desktop-based Course Registration System developed using C++ and the Qt framework. It provides a user-friendly interface for administrators, teachers, and students to manage users and courses, register for classes, and handle course schedules efficiently.
Features
	•	Admin Panel:
	•	Register new students and teachers
	•	Manage users (add, delete)
	•	Create and manage courses
	•	View and edit user and course details
	•	Course Management:
	•	Create courses with detailed schedule, instructor, department, and capacity
	•	Assign teachers to courses
	•	Enroll students in courses (with capacity checks)
	•	Student & Teacher Management:
	•	Register students with major and teachers with department
	•	View user lists with search and filtering
	•	Delete users (with cascading removal from courses)
	•	Validation & Security:
	•	Input validation for usernames, passwords, and names
	•	Prevent duplicate usernames and enforce password policies
	•	Modern UI:
	•	Intuitive, Qt-based dialog windows
	•	Visual feedback and error messages
	•	Background images and styled components
 
 Build Instructions
	1.	Requirements:
	•	Qt 5 or Qt 6 (with Widgets module)
	•	C++17 compatible compiler
	2.	Build Steps:
	•	Open `Course-Registration-System.pro` in Qt Creator
	•	Configure the project (ensure all `.ui` and resource files are present)
	•	Build and run the project
	3.	File Overview:
	•	adminwindow.cpp/h: Handles admin operations, user registration, and validation logic.
	•	course.cpp/h: Defines the `course` class, including scheduling, capacity, and enrollment logic.
	•	coursecreation.cpp/h: Dialog for creating new courses, assigning teachers, and setting schedules.
	•	mainwindow.cpp/h: Main application window and central data management.
	•	student.cpp/h, teacher.cpp/h, user.cpp/h: User classes with inheritance for different roles.
Usage
	•	Admin Login:
Access the admin panel to manage users and courses.
	•	Register Users:
Fill in the required fields for students (major) or teachers (department). Validation ensures correct input and prevents duplicate usernames.
	•	Create Courses:
Specify course name, schedule, department, capacity, and assign an instructor. The system checks for CRN uniqueness and instructor-department match.
	•	Enroll Students:
Students can be enrolled in courses up to the maximum capacity. Teachers are linked to their courses.
	•	Delete Users:
Deleting a teacher or student automatically removes them from all related courses.
Validation Rules
	•	Username: Letters, numbers, dashes, and underscores only; “admin” is reserved
	•	Password: Minimum 8 characters, no commas or whitespace
	•	Names: Letters only
 
