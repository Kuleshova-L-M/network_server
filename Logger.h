/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл модуля журнала работы
 */
#pragma once
#include <string>
#include <fstream>

/**
 * @brief Класс журнала работы
 * @details Дописывает строки с меткой времени и уровнем [INFO] или [CRITICAL] в файл.
 */
class Logger {
private:
    std::string logFilePath; ///< Путь к файлу журнала
public:
    /**
     * @brief Создаёт объект журнала.
     * @param[in] file Путь к файлу журнала.
     */
    Logger(const std::string& file);

    /**
     * @brief Записывает сообщение в журнал.
     * @param[in] msg Текст сообщения.
     * @param[in] critical Признак критической ошибки.
     */
    void write(const std::string& msg, bool critical);
};
