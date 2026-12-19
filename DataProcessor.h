/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл обработчика данных и вычислений
 */
#pragma once
#include <vector>
#include <cstdint>
#include "UserBase.h"
#include "Authenticator.h"
#include "Logger.h"

/**
 * @brief Класс обработки данных и вычислений
 * @details Проводит аутентификацию клиента, принимает бинарные векторы uint32_t
 * и возвращает произведение с насыщением на 2147483647.
 */
class DataProcessor {
private:
    UserBase& users;      ///< Ссылка на базу пользователей
    Authenticator& auth;  ///< Ссылка на модуль аутентификации
    Logger& logger;       ///< Ссылка на журнал событий

public:
    /**
     * @brief Конструктор обработчика данных.
     * @param[in] u База пользователей.
     * @param[in] a Модуль аутентификации.
     * @param[in] l Журнал событий.
     */
    DataProcessor(UserBase& u, Authenticator& a, Logger& l);

    /**
     * @brief Вычисляет произведение элементов вектора с защитой от переполнения.
     * @param[in] data Вектор чисел uint32_t.
     * @return Произведение или 2147483647 при превышении границы int32_t.
     */
    static int32_t calcProduct(const std::vector<uint32_t>& data);

    /**
     * @brief Обрабатывает один клиентский TCP-сеанс.
     * @param[in] socket Дескриптор клиентского сокета.
     */
    void process(int socket);
};
