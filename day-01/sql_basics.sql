SELECT city, aqi FROM air_quality
WHERE aqi >150 AND temp_c<25;
SELECT DISTINCT city FROM air_quality 
ORDER BY city ASC;