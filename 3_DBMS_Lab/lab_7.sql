-- LAB 7: SQL Joins

DROP DATABASE IF EXISTS Lab7_Db;
CREATE DATABASE Lab7_Db;
USE Lab7_Db;

CREATE TABLE Employee (
    employeeNumber INT PRIMARY KEY,
    firstName VARCHAR(50),
    lastName VARCHAR(50)
);

CREATE TABLE Customers (
    customerNumber INT PRIMARY KEY,
    customerName VARCHAR(100),
    salesRepEmployeeNumber INT,
    FOREIGN KEY (salesRepEmployeeNumber) REFERENCES Employee(employeeNumber)
);

CREATE TABLE Orders (
    orderNumber INT PRIMARY KEY,
    customerNumber INT,
    status VARCHAR(30),
    FOREIGN KEY (customerNumber) REFERENCES Customers(customerNumber)
);

CREATE TABLE Products (
    productCode VARCHAR(10) PRIMARY KEY,
    productName VARCHAR(100)
);

CREATE TABLE OrderDetails (
    orderNumber INT,
    productCode VARCHAR(10),
    quantityOrdered INT,
    priceEach DECIMAL(10,2),
    FOREIGN KEY (orderNumber) REFERENCES Orders(orderNumber),
    FOREIGN KEY (productCode) REFERENCES Products(productCode)
);

-- Employee 1004 has no customers assigned (used to demonstrate outer joins)
INSERT INTO Employee (employeeNumber, firstName, lastName) VALUES
(1001, 'John', 'Doe'),
(1002, 'Jane', 'Smith'),
(1003, 'Mike', 'Brown'),
(1004, 'Anna', 'White');

-- Customer 104 has no sales rep assigned (NULL, used to demonstrate outer joins)
INSERT INTO Customers (customerNumber, customerName, salesRepEmployeeNumber) VALUES
(101, 'Alpha Traders', 1001),
(102, 'Beta Corp',     1002),
(103, 'Gamma Inc',     1001),
(104, 'Delta Co',      NULL),
(105, 'Epsilon Ltd',   1003);

-- Customer 104 has no orders
INSERT INTO Orders (orderNumber, customerNumber, status) VALUES
(5001, 101, 'Shipped'),
(5002, 102, 'Pending'),
(5003, 101, 'Shipped'),
(5004, 103, 'Cancelled'),
(5005, 105, 'Pending');

INSERT INTO Products (productCode, productName) VALUES
('P001', 'Widget'),
('P002', 'Gadget'),
('P003', 'Gizmo');

INSERT INTO OrderDetails (orderNumber, productCode, quantityOrdered, priceEach) VALUES
(5001, 'P001', 10, 9.99),
(5001, 'P002', 5,  19.99),
(5002, 'P002', 3,  19.99),
(5003, 'P003', 7,  14.99),
(5004, 'P001', 2,  9.99),
(5005, 'P003', 1,  14.99);


-- 1. customerNumber, customerName, orderNumber, status for all customers and their orders
SELECT c.customerNumber, c.customerName, o.orderNumber, o.status
FROM Customers c
LEFT JOIN Orders o ON c.customerNumber = o.customerNumber;

-- 2. productCode and productName associated with each orderNumber
SELECT od.orderNumber, p.productCode, p.productName
FROM OrderDetails od
JOIN Products p ON od.productCode = p.productCode;

-- 3. customerNumber, orderNumber, status, customerName for all orders and their associated customers
SELECT o.customerNumber, o.orderNumber, o.status, c.customerName
FROM Orders o
JOIN Customers c ON o.customerNumber = c.customerNumber;

-- 4. customerNumber, customer_name, salesRepEmployeeNumber, last_name, first_name
--    for customers and their sales representatives
SELECT c.customerNumber, c.customerName AS customer_name, c.salesRepEmployeeNumber,
       e.lastName AS last_name, e.firstName AS first_name
FROM Customers c
LEFT JOIN Employee e ON c.salesRepEmployeeNumber = e.employeeNumber;

-- 5. customerNumber, customerName, employeeNumber, lastName, firstName
--    for employees and their associated customers
SELECT c.customerNumber, c.customerName, e.employeeNumber, e.lastName, e.firstName
FROM Employee e
LEFT JOIN Customers c ON e.employeeNumber = c.salesRepEmployeeNumber;

-- 6. FULL OUTER JOIN between customers and employees
--    MySQL has no native FULL OUTER JOIN, so it is simulated with
--    a LEFT JOIN, a RIGHT JOIN, and a UNION to combine both sides.
SELECT c.customerNumber, c.customerName, e.employeeNumber, e.lastName, e.firstName
FROM Customers c
LEFT JOIN Employee e ON c.salesRepEmployeeNumber = e.employeeNumber
UNION
SELECT c.customerNumber, c.customerName, e.employeeNumber, e.lastName, e.firstName
FROM Customers c
RIGHT JOIN Employee e ON c.salesRepEmployeeNumber = e.employeeNumber;

-- 7. customerNumber, orderNumber, status, customerName for all orders with associated
--    customers — using an implicit (old-style, comma) join
SELECT o.customerNumber, o.orderNumber, o.status, c.customerName
FROM Orders o, Customers c
WHERE o.customerNumber = c.customerNumber;

-- 8. Same result, using a NATURAL JOIN
--    (works because both tables share an identically named customerNumber column)
SELECT customerNumber, orderNumber, status, customerName
FROM Orders
NATURAL JOIN Customers;

-- 9. Same result, using an explicit INNER JOIN
SELECT o.customerNumber, o.orderNumber, o.status, c.customerName
FROM Orders o
INNER JOIN Customers c ON o.customerNumber = c.customerNumber;

-- 10. Same result, using JOIN ... ON customerNumber
SELECT o.customerNumber, o.orderNumber, o.status, c.customerName
FROM Orders o
JOIN Customers c
  ON o.customerNumber = c.customerNumber;

-- 11. Join across three tables: customers, orders, and order details
SELECT c.customerName, o.orderNumber, od.productCode, od.quantityOrdered, od.priceEach
FROM Customers c
JOIN Orders o ON c.customerNumber = o.customerNumber
JOIN OrderDetails od ON o.orderNumber = od.orderNumber;