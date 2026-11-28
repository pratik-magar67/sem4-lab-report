-- 1. Create a new database and make it active
drop database Pratik_Db;
CREATE DATABASE Pratik_Db;

USE Pratik_Db;

-- 2. Create Employees table
CREATE TABLE Employees (
    Employee_ID INT PRIMARY KEY,
    First_Name VARCHAR(50),
    Last_Name VARCHAR(50),
    Hire_Date DATE
);

describe Employees;

-- 3. Add Email column
ALTER TABLE Employees
ADD Email VARCHAR(100);

describe Employees;

-- 4. Rename Employees table to Staff
ALTER TABLE Employees 
RENAME TO Staff;
SHOW TABLES;

-- 5. Add Age column with a domain constraint (non-negative values)
ALTER TABLE Staff
ADD Age INT CHECK (Age >= 0);

DESCRIBE Staff;
-- 6. Create Customers table with constraints
CREATE TABLE Customers (
    Customer_ID INT PRIMARY KEY,
    FirstName VARCHAR(50) NOT NULL,
    LastName VARCHAR(50) NOT NULL,
    Email VARCHAR(100) UNIQUE,
    City VARCHAR(50) DEFAULT 'Kathmandu'
);
DESCRIBE Customers;

-- 7. Create Orders table with a foreign key
CREATE TABLE Orders (
    OrderID INT PRIMARY KEY,
    Customer_ID INT,
    OrderDate DATE,
    TotalAmount DECIMAL(10,2),
    FOREIGN KEY (Customer_ID) REFERENCES Customers(Customer_ID)
);
DESCRIBE Orders;

-- 8. Delete the Employees table (renamed to Staff)
DROP TABLE Staff;
SHOW TABLES;