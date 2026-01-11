
#include <iostream>

#include <pqxx/pqxx>
#include <string>

using namespace std;
using namespace pqxx;

void showMenu() {
    cout << "\n=== ВЫСТАВКА КОШЕК ===\n";
    cout << "1. Все кошки\n";
    cout << "2. Все владельцы\n";
    cout << "3. Все породы\n";
    cout << "4. Все выставки\n";
    cout << "5. Кошки по породе\n";
    cout << "6. Результаты выставки\n";
    cout << "7. Топ кошек по баллам\n";
    cout << "8. Статистика\n";

    cout << "\n=== ОПЕРАЦИИ ===\n";
    cout << "9. Добавить выставку\n";
    cout << "10. Добавить участника (кошка + владелец)\n";
    cout << "101. Добавить породу\n"; 
    cout << "11. Добавить судью\n";

    cout << "\n=== SQL-ИНЪЕКЦИИ (????) ===\n";
    cout << "12. Уязвимый поиск\n";
    cout << "13. UNION-инъекция\n";
    cout << "14. Уязвимое удаление\n";

    cout << "0. Выход\n";
    cout << "Выбор: ";
}

int main() {
    try {
        connection conn(
            "host=localhost port=5432 dbname=cat_exhibition "
            "user=gef password=123"
        );

        if (!conn.is_open()) {
            cout << "Ошибка подключения!" << endl;
            return 1;
        }


        cout << "Подключение успешно!\n";

        int choice;
        do {
            showMenu();
            cin >> choice;
            cin.ignore();

            work tx(conn);

            switch (choice) {

            case 1: {
                result r = tx.exec(
                    "SELECT c.cat_id, c.name, o.full_name, b.name AS breed "
                    "FROM cats c "
                    "JOIN owners o ON c.owner_id = o.owner_id "
                    "JOIN breeds b ON c.breed_id = b.breed_id "
                    "ORDER BY c.cat_id"
                );

                for (auto row : r) {
                    cout << "ID:" << row["cat_id"].as<int>()
                        << " " << row["name"].c_str()
                        << " | Владелец: " << row["full_name"].c_str()
                        << " | Порода: " << row["breed"].c_str() << "\n";
                }
                break;
            }

            case 2: {
                cout << "\n=== Все владельцы ===\n";

                result r = tx.exec(
                    "SELECT owner_id, full_name, phone, email "
                    "FROM owners "
                    "ORDER BY owner_id"
                );

                for (const auto& row : r) {
                    cout << "ID:" << row["owner_id"].as<int>()
                        << " " << row["full_name"].c_str() << "\n"
                        << "   Телефон: " << row["phone"].c_str()
                        << ", Email: " << row["email"].c_str() << "\n";
                }

                cout << "Всего владельцев: " << r.size() << "\n";
                break;
            }

            case 3: {
                cout << "\n=== Все породы ===\n";

                result r = tx.exec(
                    "SELECT b.breed_id, b.name, b.country, "
                    "COUNT(c.cat_id) AS cat_count "
                    "FROM breeds b "
                    "LEFT JOIN cats c ON b.breed_id = c.breed_id "
                    "GROUP BY b.breed_id, b.name, b.country "
                    "ORDER BY b.breed_id"
                );

                for (const auto& row : r) {
                    cout << "ID:" << row["breed_id"].as<int>()
                        << " " << row["name"].c_str()
                        << " (" << row["country"].c_str() << ")"
                        << " — кошек: " << row["cat_count"].as<int>() << "\n";
                }
                break;
            }

            case 4: {
                cout << "\n=== Все выставки ===\n";

                result r = tx.exec(
                    "SELECT e.exhibition_id, e.name, e.city, e.exhibition_date, "
                    "COUNT(r.result_id) AS participants "
                    "FROM exhibitions e "
                    "LEFT JOIN results r ON e.exhibition_id = r.exhibition_id "
                    "GROUP BY e.exhibition_id, e.name, e.city, e.exhibition_date "
                    "ORDER BY e.exhibition_date"
                );

                for (const auto& row : r) {
                    cout << "ID:" << row["exhibition_id"].as<int>()
                        << " " << row["name"].c_str()
                        << " | " << row["city"].c_str()
                        << " | Дата: " << row["exhibition_date"].as<string>()
                        << " | Участников: " << row["participants"].as<int>() << "\n";
                }
                break;
            }

            case 5: {
                cout << "Введите породу: ";
                string breed;
                getline(cin, breed);

                result r = tx.exec_params(
                    "SELECT c.name "
                    "FROM cats c "
                    "JOIN breeds b ON c.breed_id = b.breed_id "
                    "WHERE b.name = $1",
                    breed
                );

                if (r.empty()) {
                    cout << "Нет кошек данной породы\n";
                }
                else {
                    for (auto row : r)
                        cout << "• " << row[0].c_str() << "\n";
                }
                break;
            }

            case 6: {
                cout << "\n=== Результаты выставки ===\n";

                int exhibitionId;
                cout << "Введите ID выставки: ";
                cin >> exhibitionId;
                cin.ignore();

                result r = tx.exec_params(
                    "SELECT c.name AS cat_name, "
                    "       o.full_name AS owner_name, "
                    "       j.full_name AS judge_name, "
                    "       r.score, r.place "
                    "FROM results r "
                    "JOIN cats c ON r.cat_id = c.cat_id "
                    "JOIN owners o ON c.owner_id = o.owner_id "
                    "JOIN judges j ON r.judge_id = j.judge_id "
                    "WHERE r.exhibition_id = $1 "
                    "ORDER BY r.place",
                    exhibitionId
                );

                if (r.empty()) {
                    cout << "Нет результатов для данной выставки.\n";
                }
                else {
                    for (const auto& row : r) {
                        cout << "Кошка: " << row["cat_name"].c_str() << "\n"
                            << "   Владелец: " << row["owner_name"].c_str() << "\n"
                            << "   Судья: " << row["judge_name"].c_str() << "\n"
                            << "   Балл: " << row["score"].as<int>()
                            << ", Место: " << row["place"].as<int>() << "\n";
                    }
                    cout << "Всего участников: " << r.size() << "\n";
                }
                break;
            }

            case 7: {
                result r = tx.exec(
                    "SELECT c.name, r.score "
                    "FROM results r "
                    "JOIN cats c ON r.cat_id = c.cat_id "
                    "ORDER BY r.score DESC "
                    "LIMIT 3"
                );

                for (auto row : r) {
                    cout << row["name"].c_str()
                        << " — " << row["score"].as<int>() << "\n";
                }
                break;
            }

            case 8: {
                result r = tx.exec(
                    "SELECT "
                    "(SELECT COUNT(*) FROM cats) AS cats, "
                    "(SELECT COUNT(*) FROM owners) AS owners, "
                    "(SELECT COUNT(*) FROM exhibitions) AS exhibitions, "
                    "(SELECT AVG(score)::numeric(5,2) FROM results) AS avg_score"
                );

                auto row = r[0];
                cout << "Кошек: " << row["cats"].as<int>() << "\n";
                cout << "Владельцев: " << row["owners"].as<int>() << "\n";
                cout << "Выставок: " << row["exhibitions"].as<int>() << "\n";
                cout << "Средний балл: " << row["avg_score"].as<string>() << "\n";
                break;
            }
            case 9: {
                string name, city, date;

                cout << "Название выставки: ";
                getline(cin, name);
                cout << "Город: ";
                getline(cin, city);
                cout << "Дата (YYYY-MM-DD): ";
                getline(cin, date);

                //work tx(conn);
                tx.exec_params(
                    "INSERT INTO exhibitions (name, city, exhibition_date) VALUES ($1, $2, $3)",
                    name, city, date
                );
                //tx.commit();

                cout << "Выставка добавлена\n";
                break;
            }

            case 10: {
                string ownerName, phone, email;
                string catName, birth, sex;
                int breedId;

                cout << "ФИО владельца: ";
                getline(cin, ownerName);
                cout << "Телефон: ";
                getline(cin, phone);
                cout << "Email: ";
                getline(cin, email);

                cout << "Имя кошки: ";
                getline(cin, catName);
                cout << "Дата рождения (YYYY-MM-DD): ";
                getline(cin, birth);
                cout << "Пол (M/F): ";
                getline(cin, sex);
                cout << "ID породы: ";
                cin >> breedId;
                cin.ignore();

                //work tx(conn);

                result r = tx.exec_params(
                    "INSERT INTO owners (full_name, phone, email) "
                    "VALUES ($1, $2, $3) RETURNING owner_id",
                    ownerName, phone, email
                );

                int ownerId = r[0][0].as<int>();

                tx.exec_params(
                    "INSERT INTO cats (name, birth_date, sex, owner_id, breed_id) "
                    "VALUES ($1, $2, $3, $4, $5) RETURNING cat_id",
                    catName, birth, sex, ownerId, breedId
                );

                //tx.commit();
                cout << "Участник добавлен\n";
                break;
            }
            
            case 101: {
                string name, category;
                int experience;

                cout << "Название породы: ";
                getline(cin, name);
                cout << "Страна происхождения: ";
                getline(cin, category);
                cin.ignore();

                //work tx(conn);
                tx.exec_params(
                    "INSERT INTO breeds (name, country) "
                    "VALUES ($1, $2)",
                    name, category
                );
                //tx.commit();

                cout << "Порода добавлена\n";
                break;
            }

            case 11: {
                string name, category;
                int experience;

                cout << "ФИО судьи: ";
                getline(cin, name);
                cout << "Категория: ";
                getline(cin, category);
                cout << "Опыт (лет): ";
                cin >> experience;
                cin.ignore();

                //work tx(conn);
                tx.exec_params(
                    "INSERT INTO judges (full_name, category, experience_years) "
                    "VALUES ($1, $2, $3)",
                    name, category, experience
                );
                //tx.commit();

                cout << "Судья добавлен\n";
                break;
            }
  
            case 12: {
                cout << "\n=== Демонстрация SQL-инъекции: Уязвимый поиск ===\n";
                cout << "Введите имя кошки: ";
                string searchName;
                getline(cin, searchName);

                // ❌ УЯЗВИМЫЙ ЗАПРОС
                string vulnerableSQL =
                    "SELECT c.name AS cat_name, o.full_name AS owner, b.name AS breed "
                    "FROM cats c "
                    "JOIN owners o ON c.owner_id = o.owner_id "
                    "JOIN breeds b ON c.breed_id = b.breed_id "
                    "WHERE c.name LIKE '%" + searchName + "%'";

                cout << "Запрос: " << vulnerableSQL << "\n\n";

                try {
                    result res = tx.exec(vulnerableSQL);

                    if (res.empty()) {
                        cout << "Ничего не найдено\n";
                    }
                    else {
                        for (const auto& row : res) {
                            cout << "- Кошка: " << row["cat_name"].c_str()
                                << ", Владелец: " << row["owner"].c_str()
                                << ", Порода: " << row["breed"].c_str() << "\n";
                        }
                    }

                    cout << "\nПример инъекции:\n";
                    cout << "' OR '1'='1\n";
                    cout << "Покажет всех кошек!\n";

                }
                catch (const exception& e) {
                    cout << "Ошибка: " << e.what() << endl;
                }
                break;
            }

            case 13: {
                cout << "\n=== Демонстрация SQL-инъекции: UNION-based ===\n";
                cout << "Список выставок:\n";

                result exhibitions =
                    tx.exec("SELECT exhibition_id, name FROM exhibitions ORDER BY exhibition_id");

                for (const auto& row : exhibitions) {
                    cout << "ID " << row["exhibition_id"].as<int>()
                        << " - " << row["name"].c_str() << "\n";
                }

                cout << "\nВведите ID выставки: ";
                string exhibitionId;
                getline(cin, exhibitionId);

                // ❌ УЯЗВИМЫЙ UNION-запрос
                string unionSQL =
                    "SELECT c.name, r.score "
                    "FROM results r "
                    "JOIN cats c ON r.cat_id = c.cat_id "
                    "WHERE r.exhibition_id = " + exhibitionId;

                cout << "Запрос: " << unionSQL << "\n\n";
                cout << "Пример инъекции:\n";
                cout << "1 UNION SELECT email, phone FROM owners --\n";
                cout << "Покажет email и телефоны владельцев!\n\n";

                try {
                    result res = tx.exec(unionSQL);

                    if (res.empty()) {
                        cout << "Нет результатов\n";
                    }
                    else {
                        for (const auto& row : res) {
                            cout << "| " << row[0].c_str()
                                << " | " << row[1].c_str() << " |\n";
                        }
                    }
                }
                catch (const exception& e) {
                    cout << "Ошибка: " << e.what() << endl;
                }
                break;
            }
            case 14: {
                cout << "\n=== Демонстрация SQL-инъекции: Уязвимое удаление ===\n";
                cout << "Введите ID выставки для удаления результатов: ";
                string exhibitionId;
                getline(cin, exhibitionId);

                string dangerousSQL =
                    "DELETE FROM results WHERE exhibition_id = " + exhibitionId;

                cout << "Запрос: " << dangerousSQL << "\n";
                cout << "Пример инъекции:\n";
                cout << "1 OR 1=1\n";
                cout << "Удалит ВСЕ результаты всех выставок!\n";
                cout << "\n[ДЕМО] В реальной системе запрос был бы выполнен.\n";
                cout << "Защита: использовать exec_params()\n";
                break;
            }
            }

            if (choice != 0)
                tx.commit();

        } while (choice != 0);

    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}