DROP DATABASE IF EXISTS Lab6_Db;
CREATE DATABASE Lab6_Db;
USE Lab6_Db;

CREATE TABLE Customers (
    CustomerID INT PRIMARY KEY,
    FirstName VARCHAR(50) NOT NULL,
    LastName VARCHAR(50) NOT NULL,
    Email VARCHAR(100) UNIQUE
);

CREATE TABLE Orders (
    OrderID INT PRIMARY KEY,
    CustomerID INT,
    OrderDate DATE,
    TotalAmount DECIMAL(10,2),
    FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID)
);

INSERT INTO Customers (CustomerID, FirstName, LastName, Email) VALUES
(1, 'Ram',    'Sharma',  'ram.sharma@gmail.com'),
(2, 'Sita',   'Koirala', 'sita.koirala@gmail.com'),
(3, 'Hari',   'Thapa',   'hari.thapa@yahoo.com'),
(4, 'Gita',   'Rai',     'gita.rai@gmail.com'),
(5, 'Suresh', 'Sharma',  'suresh.sharma@gmail.com'),
(6, 'Maya',   'Gurung',  'maya.gurung@hotmail.com');

INSERT INTO Orders (OrderID, CustomerID, OrderDate, TotalAmount) VALUES
(1, 1, '2026-01-05', 150.00),
(2, 1, '2026-02-10', 125.00),
(3, 2, '2026-01-20', 450.00),
(4, 3, '2026-03-01',  80.00),
(5, 4, '2026-03-15', 220.00),
(6, 2, '2026-04-02',  90.00),
(7, 5, '2026-01-05', 600.00),
(8, 6, '2026-02-10',  50.00);

-- 1. Customers with gmail.com email, CustomerID between 2 and 5
SELECT * FROM Customers WHERE Email LIKE '%gmail.com%' AND CustomerID BETWEEN 2 AND 5;

-- 2. Sum of total amount per order date
SELECT OrderDate, SUM(TotalAmount) AS Total_Spent FROM Orders GROUP BY OrderDate;

-- 3. Total orders per customer
SELECT CustomerID, COUNT(*) AS Order_Count FROM Orders GROUP BY CustomerID;

-- 4. Customers grouped by LastName
SELECT LastName, COUNT(*) AS Num_Customers FROM Customers GROUP BY LastName;

-- 5. Customers whose total order amount > $500
SELECT CustomerID, SUM(TotalAmount) AS Total_Spent FROM Orders GROUP BY CustomerID HAVING SUM(TotalAmount) > 500;

-- 6. First name + total spent for customers with more than 1 order
SELECT c.FirstName, SUM(o.TotalAmount) AS Total_Spent
FROM Customers c JOIN Orders o ON c.CustomerID = o.CustomerID
GROUP BY c.CustomerID, c.FirstName
HAVING COUNT(o.OrderID) > 1;