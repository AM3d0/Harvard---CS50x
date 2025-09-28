SELECT DISTINCT name FROM PEOPLE
WHERE id IN (SELECT person_id FROM directors
WHERE movie_id IN (SELECT movie_id FROM ratings WHERE rating >= 9.0));
