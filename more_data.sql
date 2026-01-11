-- Дополнительные владельцы
INSERT INTO owners (full_name, phone, email) VALUES
('Сидоров Петр', '87005556677', 'sidorov@mail.ru'),
('Козлова Елена', '87009998877', 'kozlova@gmail.com');

-- Дополнительные кошки
INSERT INTO cats (name, birth_date, sex, owner_id, breed_id) VALUES
('Луна', '2023-01-12', 'F', 3, 1),
('Том', '2022-08-08', 'M', 4, 2);

-- Дополнительные выставки
INSERT INTO exhibitions (name, city, exhibition_date) VALUES
('Зимняя выставка', 'Алматы', '2025-01-15');

-- Дополнительные результаты
INSERT INTO results (cat_id, exhibition_id, judge_id, score, place) VALUES
(4, 3, 2, 92, 1),
(5, 3, 1, 85, 3);
