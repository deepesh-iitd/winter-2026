-- ==========================================
-- Day 4: SQLBolt Lessons 9–18 (Completed)
-- ==========================================

-- ---------- Lesson 9: Queries with Expressions ----------
-- 1. All movies and combined sales in millions of dollars
SELECT title,
       (domestic_sales + international_sales) / 1000000 AS gross_sales_millions
FROM movies
INNER JOIN boxoffice
  ON movies.id = boxoffice.movie_id;

-- 2. All movies and their ratings in percent
SELECT title,
       rating * 10 AS rating_percent
FROM movies
INNER JOIN boxoffice
  ON movies.id = boxoffice.movie_id;

-- 3. All movies released on even-numbered years
SELECT title, year
FROM movies
WHERE year % 2 = 0;


-- ---------- Lesson 10: Queries with Aggregates (Pt. 1) ----------
-- 1. Longest time an employee has been at the studio
SELECT MAX(years_employed) AS max_years_employed
FROM employees;

-- 2. Average years employed for each role
SELECT role,
       AVG(years_employed) AS avg_years_employed
FROM employees
GROUP BY role;

-- 3. Total employee years worked in each building
SELECT building,
       SUM(years_employed) AS total_years_worked
FROM employees
GROUP BY building;


-- ---------- Lesson 11: Queries with Aggregates (Pt. 2) ----------
-- 1. Number of Artists in the studio (without HAVING)
SELECT role,
       COUNT(*) AS artist_count
FROM employees
WHERE role = 'Artist';

-- 2. Number of employees in each role
SELECT role,
       COUNT(*) AS employee_count
FROM employees
GROUP BY role;

-- 3. Total years employed by all Engineers
SELECT role,
       SUM(years_employed) AS total_engineer_years
FROM employees
GROUP BY role
HAVING role = 'Engineer';


-- ---------- Lesson 12: Order of Execution ----------
-- 1. Number of movies directed by each director
SELECT director,
       COUNT(id) AS num_movies
FROM movies
GROUP BY director;

-- 2. Total domestic and international sales per director
SELECT director,
       SUM(domestic_sales + international_sales) AS total_sales
FROM movies
INNER JOIN boxoffice
  ON movies.id = boxoffice.movie_id
GROUP BY director;


-- ---------- Lesson 13: Inserting Rows ----------
-- 1. Add Toy Story 4 to movies
INSERT INTO movies (title, director, year, length_minutes)
VALUES ('Toy Story 4', 'John Lasseter', 2019, 100);

-- 2. Add Toy Story 4 boxoffice record (auto-assigned movie_id = 15)
INSERT INTO boxoffice (movie_id, rating, domestic_sales, international_sales)
VALUES (15, 8.7, 340000000, 270000000);


-- ---------- Lesson 14: Updating Rows ----------
-- 1. Fix director for A Bug's Life (id = 2)
UPDATE movies
SET director = 'John Lasseter'
WHERE id = 2;

-- 2. Fix release year for Toy Story 2
UPDATE movies
SET year = 1999
WHERE title = 'Toy Story 2';

-- 3. Fix both title and director for Toy Story 8
UPDATE movies
SET title = 'Toy Story 3',
    director = 'Lee Unkrich'
WHERE title = 'Toy Story 8';


-- ---------- Lesson 15: Deleting Rows ----------
-- 1. Remove all movies released before 2005
DELETE FROM movies
WHERE year < 2005;

-- 2. Remove all movies directed by Andrew Stanton
DELETE FROM movies
WHERE director = 'Andrew Stanton';


-- ---------- Lesson 16: Creating Tables ----------
-- 1. Create Database table
CREATE TABLE IF NOT EXISTS Database (
    Name TEXT,
    Version FLOAT,
    Download_count INTEGER
);


-- ---------- Lesson 17: Altering Tables ----------
-- 1. Add Aspect_ratio column
ALTER TABLE movies
ADD COLUMN Aspect_ratio FLOAT;

-- 2. Add Language column with default 'English'
ALTER TABLE movies
ADD COLUMN Language TEXT DEFAULT 'English';


-- ---------- Lesson 18: Dropping Tables ----------
-- 1. Drop movies table
DROP TABLE IF EXISTS movies;

-- 2. Drop boxoffice table
DROP TABLE IF EXISTS boxoffice;
