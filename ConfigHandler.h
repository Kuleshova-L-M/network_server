/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл модуля параметров командной строки и конфигурации
 */
#pragma once
#include <string>
#include <cstdint>
#include <boost/program_options.hpp>

namespace po = boost::program_options;

/**
 * @brief Класс обработки параметров командной строки и конфигурации
 * @details Хранит пути к базе клиентов и лог-файлу, TCP-порт и разбирает CLI-опции.
 */
class ConfigHandler {
private:
    std::string configFile; ///< Путь к файлу базы клиентов
    std::string logFile;    ///< Путь к файлу журнала
    uint16_t port;          ///< TCP-порт сервера
    po::options_description desc; ///< Описание допустимых параметров CLI
public:
    /** @brief Инициализирует параметры значениями по умолчанию (порт 33333). */
    ConfigHandler();

    /**
     * @brief Разбирает аргументы командной строки.
     * @param[in] argc Количество аргументов.
     * @param[in] argv Массив аргументов.
     * @return false при запросе справки или ошибке разбора, иначе true.
     */
    bool parse(int argc, char* argv[]);

    /** @brief Выводит справку по параметрам командной строки в stdout. */
    void printHelp() const;

    /** @return Путь к файлу конфигурации пользователей. */
    std::string getConfigFile() const { return configFile; }

    /** @return Путь к файлу журнала. */
    std::string getLogFile() const { return logFile; }

    /** @return Номер TCP-порта сервера. */
    uint16_t getPort() const { return port; }
};
