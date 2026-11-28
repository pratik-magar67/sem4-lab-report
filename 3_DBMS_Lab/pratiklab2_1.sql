-- Create Database 
drop database IF exists PratikLab2_1DB;
CREATE DATABASE PratikLab2_1DB;
USE PratikLab2_1DB;
-- Create Department Table
CREATE TABLE DEPARTMENT (
    Dept_ID INT PRIMARY KEY,
    Dept_Name VARCHAR(50) NOT NULL
);

-- Create Student Member Table
CREATE TABLE STUD_MEMBER (
    Roll_No INT PRIMARY KEY,
    FName VARCHAR(20),
    MName VARCHAR(20),
    SName VARCHAR(20),
    Dept_ID INT,
    Semester INT,
    Contact_No BIGINT,
    Gender CHAR(1),
    FOREIGN KEY (Dept_ID) REFERENCES DEPARTMENT(Dept_ID)
);
INSERT INTO DEPARTMENT (Dept_ID, Dept_Name) VALUES
(1, 'Information Technology'),
(2, 'Electrical'),
(3, 'Civil'),
(4, 'Mechanical'),
(5, 'Chemical');

INSERT INTO STUD_MEMBER
(Roll_No, FName, MName, SName, Dept_ID, Semester, Contact_No, Gender)
VALUES
(1, 'Ankur', 'Samir', 'Kahar', 1, 1, 272121, 'M'),
(2, 'Dhaval', 'Dhiren', 'Joshi', 1, 1, 232122, 'M'),
(3, 'Ankita', 'Biren', 'Shah', 1, 1, 112121, 'F'),
(10, 'Komal', 'Maheshkumar', 'Pandya', 2, 3, 123123, 'F'),
(13, 'Amit', 'Jitenkumar', 'Mehta', 3, 3, 453667, 'M'),
(23, 'Jinal', 'Ashish', 'Gandhi', 2, 1, 323232, 'M'),
(22, 'Ganesh', 'Asha', 'Patel', 2, 3, 124244, 'M'),
(4, 'Shweta', 'Mihir', 'Patel', 3, 1, 646342, 'F'),
(7, 'Pooja', 'Mayank', 'Desai', 3, 3, 328656, 'F'),
(8, 'Komal', 'Krishnaraj', 'Bhatia', 2, 3, 257422, 'F'),
(43, 'Kiran', 'Viraj', 'Shah', 1, 1, 754124, 'F');

SELECT * FROM DEPARTMENT;
SELECT * FROM STUD_MEMBER;
