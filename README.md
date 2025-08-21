# ACSQL – Academic Database Simulator

## Project Description

This project is an implementation of **Homework 3 – ACSQL** (CS Open CourseWare).
It simulates a lightweight **database management system** designed for a university’s secretariat to store, query, update, and secure student and course data.

The project practices:

* Working with **structs** and dynamically allocated memory.
* Implementing a **query engine** (ACSQL) inspired by SQL.
* Performing **updates and deletions** on in-memory data.
* Implementing a **custom encryption algorithm** (CBC with substitution and permutation).
* Ensuring **memory safety** with Valgrind.

---

## Data Model

The system manages four core entities:

1. **Secretariat** – the database containing all records.
2. **Student** – with `id`, `name`, `year of study`, `status` (`b` = budget, `t` = tax), and computed `average_grade`.
3. **Course (Materie)** – with `id`, `name`, and `professor`.
4. **Enrollment (Inrolare)** – relationship linking students to courses, storing 3 grades (lab, midterm, final).

Data is stored in a text file with sections: `[STUDENTI]`, `[MATERII]`, `[INROLARI]`.
The `average_grade` is not stored, but **computed dynamically** from enrollments.

---

## Tasks Overview

### **Task 1 – Database Management (10p)**

* Load the database from file (`citeste_secretariat`).
* Add a new student.
* Free all allocated memory properly.

### **Task 2 – Queries, Updates, Deletes (70p)**

#### Queries

* `SELECT <fields> FROM <table>;`
* `SELECT <fields> FROM <table> WHERE <condition>;`
* `SELECT <fields> FROM <table> WHERE <cond1> AND <cond2>;`

Supports:

* `*` for all fields.
* Filtering with operators `=, <, >, <=, >=, !=`.

#### Updates

* `UPDATE <table> SET <field> = <value> WHERE <condition>;`

Example:

```sql
UPDATE studenti SET medie_generala = 9.0 WHERE id = 0;
```

#### Deletes

* `DELETE FROM <table> WHERE <condition>;`

---

### **Task 3 – Database Encryption (20p)**

Implements a simplified **Cipher Block Chaining (CBC)** scheme with:

* **XOR with Initialization Vector (IV)**.
* **S-box** (XOR with key).
* **P-box** (permutation function).
* Padding with `0x00` if needed.

The encryption is applied to the **students vector** before storage.

---

## Input / Output

### Input

* **Database file** (`.txt`) with `[STUDENTI]`, `[MATERII]`, `[INROLARI]`.
* **Commands** entered from standard input:

  ```
  number_of_commands
  command1
  command2
  ...
  ```

### Output

* Results of `SELECT`, `UPDATE`, and `DELETE` printed to console.
