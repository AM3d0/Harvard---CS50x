SELECT movies.title FROM movies
JOIN stars AS b_star ON movies.id = b_star.movie_id
JOIN people AS b_people ON b_star.person_id = b_people.id
JOIN stars AS j_star ON movies.id = j_star.movie_id
JOIN people AS j_people ON j_star.person_id = j_people.id
WHERE b_people.name = "Bradley Cooper" AND j_people.name = "Jennifer Lawrence";
