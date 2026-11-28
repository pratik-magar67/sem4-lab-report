-- Create Database
drop database IF exists school_db;
CREATE DATABASE school_db;

USE school_db;

-- Create Teacher Table
CREATE TABLE Teacher (
    Teacher_ID INT PRIMARY KEY,
    Teacher_Name VARCHAR(100)
);

-- Create Student Table
CREATE TABLE Student (
    Student_ID INT PRIMARY KEY,
    Student_Name VARCHAR(100),
    Class VARCHAR(50),
    Teacher_ID INT,
    FOREIGN KEY (Teacher_ID) REFERENCES Teacher(Teacher_ID)
);

-- Insert Sample Data into Teacher Table
INSERT INTO Teacher (Teacher_ID, Teacher_Name)
VALUES
(1, 'Mr. Karki'),
(2, 'Mrs. Sharma');

-- Insert Sample Data into Student Table
INSERT INTO Student (Student_ID, Student_Name, Class, Teacher_ID)
VALUES
(101, 'Aayush', 'BSc CSIT', 1),
(102, 'Nabin', 'BSc CSIT', 1),
(103, 'Sujan', 'BCA', 2),
(104, 'Anisha', 'BSc CSIT', 1),
(105, 'Rita', 'BCA', 2);

-- Query (a)
-- List all students taught by Mr. Karki
SELECT
    Student_Name,
    Class
FROM Student
JOIN Teacher
ON Student.Teacher_ID = Teacher.Teacher_ID
WHERE Teacher_Name = 'Mr. Karki';

-- Query (b)
-- Find how many students are assigned to each teacher
SELECT
    Teacher_Name,
    COUNT(Student.Student_ID) AS Total_Students
FROM Teacher
LEFT JOIN Student
ON Teacher.Teacher_ID = Student.Teacher_ID
GROUP BY Teacher_Name;