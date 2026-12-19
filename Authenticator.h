/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл модуля аутентификации клиентов
 */
#pragma once
#include <string>
#include "UserBase.h"

/**
 * @brief Класс аутентификации клиентов
 * @details Генерирует случайную соль (16 hex-символов), вычисляет SHA-256
 * от конкатенации соли и пароля в верхнем регистре и проверяет учётные данные.
 */
class Authenticator {
public:
    /**
     * @brief Генерирует случайную соль для сеанса.
     * @return Строка из 16 шестнадцатеричных символов в верхнем регистре.
     */
    std::string genSalt() const;

    /**
     * @brief Вычисляет хэш SHA-256(salt + pass) в верхнем hex-регистре.
     * @param[in] salt Соль сеанса.
     * @param[in] pass Пароль пользователя.
     * @return Шестнадцатеричный дайджест длиной 64 символа.
     */
    std::string calcHash(const std::string& salt, const std::string& pass) const;

    /**
     * @brief Проверяет подлинность клиента по базе пользователей.
     * @param[in] login Логин клиента.
     * @param[in] clientHash Хэш, присланный клиентом.
     * @param[in] salt Соль, выданная сервером.
     * @param[in] users Загруженная база пользователей.
     * @return true, если пользователь существует и хэши совпадают, иначе false.
     */
    bool checkAuth(const std::string& login, const std::string& clientHash, const std::string& salt, const UserBase& users) const;
};
