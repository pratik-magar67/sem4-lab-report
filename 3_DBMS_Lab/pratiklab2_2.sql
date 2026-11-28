-- Create Database 
drop database IF exists PratikLab2DB;
CREATE DATABASE PratikLab2DB;
USE PratikLab2DB;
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

-- Display the names and contact numbers of all student members
SELECT FName, SName, Contact_No
FROM Stud_Member;

-- Give the names and roll numbers of all students of Information Technology who are members.
SELECT S.Roll_No, S.FName, S.SName
FROM Stud_Member S
JOIN Department D
ON S.Dept_ID = D.Dept_ID
WHERE D.Dept_Name = 'Information Technology';


SELECT DISTINCT D.Dept_Name
FROM Department D
JOIN Stud_Member S
ON D.Dept_ID = S.Dept_ID;

SELECT Dept_Name
FROM Department
WHERE Dept_ID NOT IN
(
    SELECT DISTINCT Dept_ID
    FROM Stud_Member
);

SELECT Dept_Name
FROM Department;

SELECT COUNT(*) AS Total_Students
FROM Stud_Member S
JOIN Department D
ON S.Dept_ID = D.Dept_ID
WHERE D.Dept_Name = 'Electrical';

SELECT *
FROM Stud_Member
WHERE FName LIKE 'A%';

SELECT *
FROM Stud_Member
WHERE Gender = 'M';

SELECT *
FROM Stud_Member
WHERE Semester = 3;

SELECT *
FROM Stud_Member
WHERE Gender = 'F'
ORDER BY FName ASC;

