\c cat_exhibition

-- Владельцы
INSERT INTO owners (full_name, phone, email) VALUES
('Иванов Иван', '87001234567', 'ivanov@mail.ru'),
('Петрова Мария', '87007654321', 'petrova@gmail.com');

-- Породы
INSERT INTO breeds (name, country) VALUES
('Британская короткошерстная', 'Великобритания'),
('Мейн-кун', 'США'),
('Сиамская', 'Таиланд');

-- Кошки
INSERT INTO cats (name, birth_date, sex, owner_id, breed_id) VALUES
('Барсик', '2022-05-10', 'M', 1, 1),
('Мурка', '2021-03-15', 'F', 2, 2),
('Снежок', '2020-11-20', 'M', 1, 3);

-- Судьи
INSERT INTO judges (full_name, category, experience_years) VALUES
('Смирнов А.А.', 'Международный', 15),
('Кузнецова Е.В.', 'Национальный', 8);

-- Выставки
INSERT INTO exhibitions (name, city, exhibition_date) VALUES
('Весенняя выставка', 'Алматы', '2024-04-20'),
('Осенняя выставка', 'Астана', '2024-10-05');

-- Результаты
INSERT INTO results (cat_id, exhibition_id, judge_id, score, place) VALUES
(1, 1, 1, 95, 1),
(2, 1, 2, 88, 2),
(3, 2, 1, 90, 1);
