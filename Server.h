/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл сетевого сервера
 */
#pragma once
#include <netinet/in.h>
#include "ConfigHandler.h"
#include "Logger.h"
#include "UserBase.h"
#include "Authenticator.h"
#include "DataProcessor.h"

/**
 * @brief Класс сетевого сервера
 * @details Создаёт TCP-сокет, включает SO_REUSEADDR, запускает bind/listen
 * и обрабатывает подключения в цикле accept.
 */
class Server {
private:
    int server_socket;    ///< Дескриптор слушающего сокета
    uint16_t port;        ///< Порт сервера
    ConfigHandler config; ///< Конфигурация сервера
    Logger logger;        ///< Журнал событий
    UserBase users;       ///< База пользователей
    Authenticator auth;   ///< Модуль аутентификации
    DataProcessor calc;   ///< Обработчик клиентских сеансов
public:
    /**
     * @brief Конструктор сервера.
     * @param[in] cfg Объект конфигурации.
     */
    explicit Server(const ConfigHandler& cfg);

    /** @brief Загружает базу пользователей и запускает цикл приёма соединений. */
    void start();
};
