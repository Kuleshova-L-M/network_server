/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл базы данных пользователей
 */
#pragma once
#include <string>
#include <map>

/**
 * @brief Класс базы данных пользователей
 * @details Загружает пары логин:пароль из файла и предоставляет поиск учётных записей.
 */
class UserBase {
private:
    std::map<std::string, std::string> users; ///< Таблица логин -> пароль
public:
    /**
     * @brief Загружает пользователей из файла.
     * @param[in] file Путь к файлу конфигурации.
     */
    void load(const std::string& file);

    /**
     * @brief Проверяет наличие пользователя в базе.
     * @param[in] login Логин пользователя.
     * @return true, если логин найден.
     */
    bool checkUser(const std::string& login) const;

    /**
     * @brief Возвращает пароль пользователя.
     * @param[in] login Логин пользователя.
     * @return Пароль или пустую строку, если пользователь не найден.
     */
    std::string getPass(const std::string& login) const;
};
