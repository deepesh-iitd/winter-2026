-- LC 1757 | Use '=' not '=='
SELECT product_id FROM Products
WHERE low_fats = 'Y' AND recyclable = 'Y';

-- LC 584 | '!=' drops NULLs, always include IS NULL
SELECT name FROM Customer
WHERE referee_id != 2 OR referee_id IS NULL;

-- LC 595
SELECT name, population, area FROM World
WHERE area >= 3000000 OR population >= 25000000;

-- LC 1148
SELECT DISTINCT author_id AS id FROM Views
WHERE author_id = viewer_id
ORDER BY id ASC;

-- LC 1683 | Use CHAR_LENGTH() (counts chars, not bytes like LENGTH(); never COUNT() in WHERE)
SELECT tweet_id FROM Tweets
WHERE CHAR_LENGTH(content) > 15;

-- LC 1378 | Prefer LEFT JOIN from base table over RIGHT JOIN
SELECT eu.unique_id, e.name FROM Employees e
LEFT JOIN EmployeeUNI eu
ON e.id = eu.id;

-- LC 1068 | Drop redundant IS NOT NULL on primary key
SELECT p.product_name, s.year, s.price FROM Sales s
JOIN Product p
ON s.product_id = p.product_id;

-- LC 1581 | Anti-join: check IS NULL on right table's PK (not amount) & count visit_id
SELECT V.customer_id, COUNT(V.visit_id) AS count_no_trans FROM Visits V
LEFT JOIN Transactions T
ON V.visit_id = T.visit_id
WHERE T.transaction_id IS NULL
GROUP BY V.customer_id