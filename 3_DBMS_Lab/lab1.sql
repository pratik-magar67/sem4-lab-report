drop database IF exists librarymanagementDB;
CREATE DATABASE librarymanagementDB;
USE librarymanagementDB;

CREATE TABLE BOOK (
    Book_ID INT PRIMARY KEY,
    Title VARCHAR(100),
    Author VARCHAR(50),
    Price DECIMAL(8,2)
);
 
CREATE TABLE MEMBER (
    Member_ID INT PRIMARY KEY,
    Name VARCHAR(50),
    Address VARCHAR(100),
    Phone_Number VARCHAR(15)
);
 
CREATE TABLE BORROWS (
    Member_ID INT,
    Book_ID INT,
    Borrow_Date DATE,
    Return_Date DATE,
    FOREIGN KEY (Member_ID) REFERENCES MEMBER(Member_ID),
    FOREIGN KEY (Book_ID) REFERENCES BOOK(Book_ID)
);

INSERT INTO BOOK (Book_ID, Title, Author, Price)
VALUES
(101,'Database Systems','XYZ',850),
(102,'Operating System','Silberschatz',950),
(103,'Computer Networks','XYZ',700),
(104,'Java Programming','Herbert Schildt',1000);

INSERT INTO MEMBER (Member_ID, Name, Address, Phone_Number)
VALUES
(1,'Ram Sharma','Kathmandu','9841000001'),
(2,'Sita Karki','Pokhara','9841000002'),
(3,'Hari Thapa','Kathmandu','9841000003');

INSERT INTO BORROWS (Member_ID, Book_ID, Borrow_Date, Return_Date)
VALUES
(1,101,'2026-07-01',NULL),
(2,102,'2026-07-02','2026-07-10'),
(3,103,'2026-07-03',NULL);

SELECT Name, Phone_Number FROM MEMBER WHERE Address = 'Kathmandu';

SELECT m.Name AS Member_Name, b.Title AS Book_Title, br.Borrow_Date
FROM BORROWS br
JOIN MEMBER m ON br.Member_ID = m.Member_ID
JOIN BOOK b ON br.Book_ID = b.Book_ID
WHERE br.Return_Date IS NULL;

SELECT * FROM BOOK WHERE Author = 'XYZ';