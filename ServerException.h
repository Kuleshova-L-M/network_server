/** @file
 * @author Кулешова Л.М. (25ПИ1)
 * @version 1.0
 * @date 20.11.2026
 * @copyright ПГУ
 * @warning Учебный проект vcalc_server
 * @brief Заголовочный файл модуля исключений сервера
 */
#pragma once
#include <exception>
#include <string>

/**
 * @brief Класс исключений сервера
 * @details Наследуется от std::exception, хранит сообщение и признак критичности.
 */
class ServerException : public std::exception {
private:
    std::string msg; ///< Текст сообщения об ошибке
    bool critical;   ///< Признак критической ошибки
public:
    /**
     * @brief Конструктор исключения сервера.
     * @param[in] message Текст ошибки.
     * @param[in] isCritical Флаг критичности.
     */
    ServerException(std::string message, bool isCritical);

    /** @return C-строка с описанием ошибки. */
    const char* what() const noexcept override;

    /** @return true, если ошибка критическая. */
    bool isCritical() const { return critical; }
};
