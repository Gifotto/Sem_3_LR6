
\set AUTOCOMMIT on

--CREATE DATABASE cat_exhibition;
\c cat_exhibition

DROP TABLE IF EXISTS results CASCADE;
DROP TABLE IF EXISTS exhibitions CASCADE;
DROP TABLE IF EXISTS judges CASCADE;
DROP TABLE IF EXISTS cats CASCADE;
DROP TABLE IF EXISTS breeds CASCADE;
DROP TABLE IF EXISTS owners CASCADE;

-- Таблица владельцев
CREATE TABLE owners (
    owner_id SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    phone VARCHAR(20),
    email VARCHAR(100) UNIQUE
);

-- Таблица пород
CREATE TABLE breeds (
    breed_id SERIAL PRIMARY KEY,
    name VARCHAR(50) NOT NULL UNIQUE,
    country VARCHAR(50)
);

-- Таблица кошек
CREATE TABLE cats (
    cat_id SERIAL PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    birth_date DATE,
    sex CHAR(1),
    owner_id INTEGER REFERENCES owners(owner_id) ON DELETE CASCADE,
    breed_id INTEGER REFERENCES breeds(breed_id) ON DELETE SET NULL
);

-- Таблица судей
CREATE TABLE judges (
    judge_id SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    category VARCHAR(50),
    experience_years INTEGER
);

-- Таблица выставок
CREATE TABLE exhibitions (
    exhibition_id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    city VARCHAR(50),
    exhibition_date DATE
);

-- Таблица результатов
CREATE TABLE results (
    result_id SERIAL PRIMARY KEY,
    cat_id INTEGER REFERENCES cats(cat_id) ON DELETE CASCADE,
    exhibition_id INTEGER REFERENCES exhibitions(exhibition_id) ON DELETE CASCADE,
    judge_id INTEGER REFERENCES judges(judge_id) ON DELETE SET NULL,
    score INTEGER,
    place INTEGER
);
