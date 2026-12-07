-- ==========================================
-- SQLBolt Lesson 7: OUTER JOINs
-- ==========================================

-- 1. Find the list of all buildings that have employees
SELECT DISTINCT building
FROM employees;

-- 2. Find the list of all buildings and their capacity
SELECT building_name, capacity
FROM buildings;

-- 3. List all buildings and the distinct employee roles in each building (including empty buildings)
SELECT DISTINCT building_name, role
FROM buildings
LEFT JOIN employees
    ON buildings.building_name = employees.building;


-- ==========================================
-- SQLBolt Lesson 8: A short note on NULLs
-- ==========================================

-- 1. Find the name and role of all employees who have not been assigned to a building
SELECT name, role
FROM employees
WHERE building IS NULL;

-- 2. Find the names of the buildings that hold no employees
SELECT building_name
FROM buildings
LEFT JOIN employees
    ON buildings.building_name = employees.building
WHERE employees.name IS NULL;
