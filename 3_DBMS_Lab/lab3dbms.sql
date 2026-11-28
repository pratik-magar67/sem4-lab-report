-- 1. Create a new database and make it the active database
CREATE DATABASE Pratik_Db;
USE Pratik_Db;

-- 2. Create an Employees table
CREATE TABLE Employees (
    EmployeeID INT PRIMARY KEY,
    FirstName VARCHAR(50),
    LastName VARCHAR(50),
    HireDate DATE
);

-- 3. Add a new column named Email
ALTER TABLE Employees
ADD Email VARCHAR(100);

-- 4. Rename the Employees table to Staff
ALTER TABLE Employees
RENAME TO Staff;

-- 5. Add an Age column with a domain constraint (non-negative values)
ALTER TABLE Staff
ADD Age INT CHECK (Age >= 0);

-- 6. Create a Customers table with constraints
CREATE TABLE Customers (
    CustomerID INT PRIMARY KEY,
    CustomerName VARCHAR(100) NOT NULL,
    Email VARCHAR(100) UNIQUE,
    City VARCHAR(50) DEFAULT 'Unknown'
);

-- 7. Create an Orders table with a foreign key relationship
CREATE TABLE Orders (
    OrderID INT PRIMARY KEY,
    OrderDate DATE,
    CustomerID INT,
    FOREIGN KEY (CustomerID)
        REFERENCES Customers(CustomerID)
);

-- 8. Delete the Employees (now Staff) table
DROP TABLE Staff;