DROP DATABASE IF EXISTS Company_DB;
CREATE DATABASE Company_DB;
USE Company_DB;

CREATE TABLE Departments (
    dept_no INT PRIMARY KEY,
    dept_name VARCHAR(50),
    dept_location VARCHAR(50)
);

CREATE TABLE Employees (
    emp_id INT PRIMARY KEY,
    emp_name VARCHAR(50),
    emp_salary DECIMAL(10,2)
);

DROP USER IF EXISTS 'Radha'@'localhost';
CREATE USER 'Radha'@'localhost' IDENTIFIED BY 'Radha123';

GRANT ALL PRIVILEGES ON Company_DB.Employees TO 'Radha'@'localhost';
SHOW GRANTS FOR 'Radha'@'localhost';

GRANT SELECT, INSERT, UPDATE ON Company_DB.Departments TO 'Radha'@'localhost' WITH GRANT OPTION;
SHOW GRANTS FOR 'Radha'@'localhost';

REVOKE ALL PRIVILEGES ON Company_DB.Employees FROM 'Radha'@'localhost';
SHOW GRANTS FOR 'Radha'@'localhost';

REVOKE SELECT, INSERT, UPDATE ON Company_DB.Departments FROM 'Radha'@'localhost';
SHOW GRANTS FOR 'Radha'@'localhost';

SET autocommit = 0;
DROP TABLE IF EXISTS Class;
CREATE TABLE Class (Name VARCHAR(50), ID INT PRIMARY KEY) ENGINE=InnoDB;

INSERT INTO Class VALUES ('anu',1),('brindha',2),('bina',3),('divya',4),('paru',5),('lune',7);
COMMIT;
SELECT * FROM Class;

INSERT INTO Class VALUES ('gayathri',9);
SELECT * FROM Class;

UPDATE Class SET Name = 'hema' WHERE ID = 9;
SELECT * FROM Class;
SAVEPOINT A;

INSERT INTO Class VALUES ('indu',11);
SAVEPOINT B;

INSERT INTO Class VALUES ('janani',13);
SELECT * FROM Class;

ROLLBACK TO B;
SELECT * FROM Class;

ROLLBACK TO A;
SELECT * FROM Class;
COMMIT;