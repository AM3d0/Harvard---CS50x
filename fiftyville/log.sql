-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Get general information about crime
SELECT description FROM crime_scene_reports
WHERE year = 2024 AND month = 7 AND day = 28 AND street = "Humphrey Street";

-- Get information from witnesses
SELECT * FROM interviews
WHERE year = 2024 AND month = 7 AND day = 28;

-- We know now, that the theft left with his/her car within 10 minutes after theft

SELECT name FROM people
WHERE license_plate IN
(SELECT license_plate FROM bakery_security_logs
WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute BETWEEN 15 AND 25);

-- Now we have all the names of the car, which left within 10 minutes after theft: Vanessa, Barry, Iman, Sofia, Luca, Diana, Kelsey, Bruce

-- We also know, that the theft was at the atm in the same day. We need all the names who were at the atm. The names who are matching the car event and atm event are suspects
-- From the atm machine we get the account number. From the account number we get the person_id from bank_accounts. Through the ids we get the names

SELECT name FROM people WHERE id IN
(SELECT person_id FROM bank_accounts
WHERE account_number IN
(SELECT account_number FROM atm_transactions
WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = "Leggett Street"));

-- We have the following names: Kenny, Iman, Benista, Taylor, Brooke, Luca, Diana, Bruce, Kaelyn
-- We check now, which names are the same names from the backery, who left within 10 minutes after the theft: Iman, Luca, Diana, Bruce
-- These four names are the current suspects

-- Since we know, that the suspect took the the earliest flight out of Fiftyville the next day.
-- We need to get the id of that airport: 8

SELECT id FROM airports WHERE city = 'Fiftyville';

-- We look up for the earlist flight from that airport and its destination
-- earlist flight id: 36;
-- dest airport id: 4;
SELECT id, hour, minute, destination_airport_id
FROM flights
WHERE year = 2024
AND month = 7
AND day = 29
AND origin_airport_id = 8 -- Id from sql before
ORDER BY hour, minute
LIMIT 1;

-- destination airports id got from sql before. Now we are getting destination city through id: New York City
SELECT city FROM airports WHERE id = 4;

-- Now we check all the passengers name in the flight with id = 36 and passport number of the passengers of this flight
-- Names: Kenny, Sofia, Taylor, Luca, Kelsey, Edward, Bruce, Doris
-- Names, which were in ATM and backery: Luca, Bruce
-- Suspects are now Luca and Bruce

SELECT name FROM people
WHERE passport_number IN
(SELECT passport_number FROM passengers
WHERE flight_id = 36);

-- We also know, that the thief had a call wich lasted less than a minute during the theft
-- We can check all phone calls which lasted less than 60 seconds
-- Then we identify names from these phone numbers: Kenny, Sofia, Benista, Taylor, Diana, Kelsey, Bruce, Carin

SELECT name FROM people WHERE phone_number IN
(SELECT caller FROM phone_calls
WHERE year = 2024 AND month = 7 AND day = 28
AND duration < 60);

-- The only name which matches the passenger list, bakery, atm machine is Bruce
-- The thief is Bruce

-- The comlicit was the receiver of that phone call
-- The number of Bruce: (367) 555-5533

SELECT name FROM people WHERE phone_number =
(SELECT receiver FROM phone_calls
WHERE caller = "(367) 555-5533" AND year = 2024
AND month = 7 AND day = 28 AND duration < 60);

-- the name of the receiver is Robin

