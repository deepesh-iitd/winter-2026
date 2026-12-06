-- SQLBolt Lesson 6: Multi-table queries with INNER JOIN

-- 1. Find the domestic and international sales for each movie
SELECT m.title, b.domestic_sales, b.international_sales
FROM movies m
INNER JOIN boxoffice b
    ON m.id = b.movie_id;

-- 2. Show the sales numbers for each movie that did better internationally than domestically
SELECT m.title, b.domestic_sales, b.international_sales
FROM movies m
INNER JOIN boxoffice b
    ON m.id = b.movie_id
WHERE b.international_sales > b.domestic_sales;

-- 3. List all the movies by their ratings in descending order
SELECT m.title, b.rating
FROM movies m
INNER JOIN boxoffice b
    ON m.id = b.movie_id
ORDER BY b.rating DESC;
