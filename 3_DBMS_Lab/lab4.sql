-- =========================
-- LAB 4: DML AND AGGREGATE FUNCTIONS
-- =========================

-- 1. Create Database
drop database lab4_db;
CREATE DATABASE lab4_db;
USE lab4_db;

-- 2. Create Customers Table
CREATE TABLE Customers (
    CustomerID INT PRIMARY KEY,
    FirstName VARCHAR(50) NOT NULL,
    LastName VARCHAR(50) NOT NULL,
    Email VARCHAR(100) UNIQUE
);

-- 3. Create Orders Table
CREATE TABLE Orders (
    OrderID INT PRIMARY KEY,
    CustomerID INT,
    OrderDate DATE,
    TotalAmount DECIMAL(10,2),
    FOREIGN KEY (CustomerID) REFERENCES Customers(CustomerID)
);

-- 4. Insert Records into Customers Table
INSERT INTO Customers (CustomerID, FirstName, LastName, Email)
VALUES
(1, 'Ram', 'Sharma', 'ram@gmail.com'),
(2, 'Sita', 'Karki', 'sita@gmail.com'),
(3, 'Hari', 'Thapa', 'hari@gmail.com');
SELECT * FROM Customers;

-- 5. Insert Records into Orders Table
INSERT INTO Orders (CustomerID, OrderID, OrderDate, TotalAmount)
VALUES
(1, 1, '2026-07-16', 150.00),
(2, 2, '2026-07-17', 200.00),
(1, 3, '2026-07-18', 250.00),
(3, 4, '2026-07-19', 100.00);
SELECT * FROM Orders;

-- 6. Update Email of CustomerID = 1
UPDATE Customers
SET Email = 'CSIT2080@gmail.com'
WHERE CustomerID = 1;
SELECT * FROM Customers;

-- 7. Update Total Amount of OrderID = 1
UPDATE Orders
SET TotalAmount = 175.00
WHERE OrderID = 1;
SELECT * FROM Orders;

-- 8. Delete OrderID = 2 and CustomerID = 2
DELETE FROM Orders
WHERE OrderID = 2;

DELETE FROM Customers
WHERE CustomerID = 2;
SELECT * FROM Orders;

-- 9. Count Total Customers
SELECT COUNT(*) AS Total_Customers
FROM Customers;

-- 10. Count Total Orders
SELECT COUNT(*) AS Total_Orders
FROM Orders;

-- 11. Calculate Total Sales Amount
SELECT SUM(TotalAmount) AS Total_Sales
FROM Orders;

-- 12. Find Average Order Amount
SELECT AVG(TotalAmount) AS Average_Order_Amount
FROM Orders;

-- 13. Find Lowest Order Amount
SELECT MIN(TotalAmount) AS Lowest_Order_Amount
FROM Orders;

-- 14. Find Highest Order Amount
SELECT MAX(TotalAmount) AS Highest_Order_Amount
FROM Orders;

-- 15. Calculate Total Amount of Orders for Each Customer
SELECT
    CustomerID,
    SUM(TotalAmount) AS Total_Amount
FROM Orders
GROUP BY CustomerID;

-- 16. Display Customers Who Have Spent More Than $200
SELECT
    c.FirstName,
    c.LastName,
    SUM(o.TotalAmount) AS Total_Amount_Spent
FROM Customers c
JOIN Orders o
ON c.CustomerID = o.CustomerID
GROUP BY c.CustomerID, c.FirstName, c.LastName
HAVING SUM(o.TotalAmount) > 200;